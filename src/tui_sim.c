#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#include "vector2.h"
#include "physics.h"
#include "integrator.h"
#include "spacecraft.h"
#include "orbit.h"
#include "manuoevre.h"
#include "hoffman.h"

#define EARTH_MU     3.986004418e14
#define EARTH_RADIUS 6371000.0
#define PI           3.14159265358979323846

// Radar Viewport Dimensions (characters)
#define MAP_W 56
#define MAP_H 27

static struct termios orig_termios;

// Restore terminal settings on exit
static void disable_raw_mode(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    printf("\033[?25h\033[0m\n"); // Show cursor & reset colors
}

// Enable non-blocking single-key input on macOS/POSIX
static void enable_raw_mode(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disable_raw_mode);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    printf("\033[?25l\033[2J"); // Hide cursor & clear screen once
}

static char read_key(void) {
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) == 1) {
        return c;
    }
    return 0;
}

// Normalize angle to [-PI, PI]
static double wrap_angle(double a) {
    while (a > PI)  a -= 2.0 * PI;
    while (a < -PI) a += 2.0 * PI;
    return a;
}

// Map world coordinates (meters) to ASCII grid coordinates
static void world_to_screen(double wx, double wy, double max_range, int *sx, int *sy) {
    double norm_x = wx / max_range;
    double norm_y = wy / max_range;
    // Multiply X by 2.0 to compensate for terminal character height/width aspect ratio
    *sx = (int)(MAP_W / 2.0 + norm_x * (MAP_W / 2.2));
    *sy = (int)(MAP_H / 2.0 - norm_y * (MAP_H / 2.2));
}

int main(void) {
    enable_raw_mode();

    // 1. Initialize Spacecraft (400 km) and Target Station (7,000 km)
    double r_initial = EARTH_RADIUS + 400000.0;
    double r_target  = EARTH_RADIUS + 7000000.0;

    Spacecraft ship = {
        { r_initial, 0.0 },
        { 0.0, sqrt(EARTH_MU / r_initial) }
    };

    Spacecraft station = {
        { r_target, 0.0 },
        { 0.0, sqrt(EARTH_MU / r_target) }
    };

    // Precompute reference Hohmann transfer values
    h_burns ref_burns;
    compute_hohmann_burns(&ship, EARTH_MU, r_target, &ref_burns);
    double omega_station  = sqrt(EARTH_MU / pow(r_target, 3));
    double target_phase   = calculate_phase_angle(omega_station, ref_burns.TOF);

    // Simulation state
    double sim_time       = 0.0;
    int warp_levels[]     = { 1, 10, 50, 200, 500 };
    int warp_idx          = 2; // Start at 50x warp so orbit motion is immediately visible
    bool paused           = false;
    bool hohmann_active   = false;
    double auto_burn2_time = -1.0;
    char status_msg[128]  = "Ready. Use [.] to warp to phase angle, then press [H] for Hohmann Burn 1.";

    const double base_dt = 0.5; // Physics sub-step in seconds

    while (true) {
        // --- 1. HANDLE INPUT ---
        char key = read_key();
        if (key == 'q' || key == 'Q') {
            break;
        } else if (key == 'p' || key == 'P') {
            paused = !paused;
            snprintf(status_msg, sizeof(status_msg), paused ? "SIMULATION PAUSED" : "SIMULATION RESUMED");
        } else if (key == '.') {
            if (warp_idx < 4) warp_idx++;
        } else if (key == ',') {
            if (warp_idx > 0) warp_idx--;
        } else if (key == 'w' || key == 'W') {
            apply_impulsive_burn(&ship, BURN_PROGRADE, 10.0);
            snprintf(status_msg, sizeof(status_msg), "Manual Burn: +10.0 m/s PROGRADE");
        } else if (key == 's' || key == 'S') {
            apply_impulsive_burn(&ship, BURN_RETROGRADE, 10.0);
            snprintf(status_msg, sizeof(status_msg), "Manual Burn: -10.0 m/s RETROGRADE");
        } else if (key == 'i' || key == 'I') {
            apply_impulsive_burn(&ship, BURN_PROGRADE, 1.0);
            snprintf(status_msg, sizeof(status_msg), "Fine RCS: +1.0 m/s PROGRADE");
        } else if (key == 'k' || key == 'K') {
            apply_impulsive_burn(&ship, BURN_RETROGRADE, 1.0);
            snprintf(status_msg, sizeof(status_msg), "Fine RCS: -1.0 m/s RETROGRADE");
        } else if (key == 'h' || key == 'H') {
            h_burns live_burns;
            compute_hohmann_burns(&ship, EARTH_MU, r_target, &live_burns);
            if (!hohmann_active) {
                if (live_burns.del_v1 >= 0)
                    apply_impulsive_burn(&ship, BURN_PROGRADE, live_burns.del_v1);
                else
                    apply_impulsive_burn(&ship, BURN_RETROGRADE, fabs(live_burns.del_v1));

                hohmann_active = true;
                auto_burn2_time = sim_time + live_burns.TOF;
                warp_idx = 2; // Drop warp to safe level during transfer
                snprintf(status_msg, sizeof(status_msg),
                         "HOHMANN BURN 1 (%+.1f m/s)! Coasting %.0fs to apogee...",
                         live_burns.del_v1, live_burns.TOF);
            } else {
                // Allow manual trigger of Burn 2 at apogee
                if (live_burns.del_v2 >= 0)
                    apply_impulsive_burn(&ship, BURN_PROGRADE, live_burns.del_v2);
                else
                    apply_impulsive_burn(&ship, BURN_RETROGRADE, fabs(live_burns.del_v2));

                hohmann_active = false;
                auto_burn2_time = -1.0;
                snprintf(status_msg, sizeof(status_msg),
                         "HOHMANN BURN 2 (%+.1f m/s)! Orbit circularized.", live_burns.del_v2);
            }
        }

        // --- 2. ADVANCE PHYSICS ---
        int warp = warp_levels[warp_idx];
        if (!paused) {
            int steps = warp * 2; // Since base_dt = 0.5s, 2 steps = 1s * warp per frame
            for (int i = 0; i < steps; i++) {
                // Auto-execute Burn 2 when Hohmann TOF completes
                if (hohmann_active && auto_burn2_time > 0 && sim_time >= auto_burn2_time) {
                    if (ref_burns.del_v2 >= 0)
                        apply_impulsive_burn(&ship, BURN_PROGRADE, ref_burns.del_v2);
                    else
                        apply_impulsive_burn(&ship, BURN_RETROGRADE, fabs(ref_burns.del_v2));

                    hohmann_active = false;
                    auto_burn2_time = -1.0;
                    warp_idx = 0; // Drop to 1x warp upon arrival
                    snprintf(status_msg, sizeof(status_msg),
                             "AUTO BURN 2 EXECUTED (%+.1f m/s)! Use [I/K] for fine trim.", ref_burns.del_v2);
                }

                integrate(&ship, EARTH_MU, base_dt);
                integrate(&station, EARTH_MU, base_dt);
                sim_time += base_dt;
            }
        }

        // --- 3. COMPUTE TELEMETRY ---
        OrbitalElements orbit;
        bool valid_orbit = calculate_orbit(ship, EARTH_MU, EARTH_RADIUS, &orbit);

        double ship_r   = hypot(ship.position.x, ship.position.y);
        double ship_alt = (ship_r - EARTH_RADIUS) / 1000.0;
        double ship_spd = hypot(ship.velocity.x, ship.velocity.y);

        // Relative distance & closing velocity
        double dx = station.position.x - ship.position.x;
        double dy = station.position.y - ship.position.y;
        double dist_km = hypot(dx, dy) / 1000.0;

        double dvx = station.velocity.x - ship.velocity.x;
        double dvy = station.velocity.y - ship.velocity.y;
        double rel_spd = hypot(dvx, dvy);

        // Phase angle (Station angle minus Ship angle)
        double theta_ship    = atan2(ship.position.y, ship.position.x);
        double theta_station = atan2(station.position.y, station.position.x);
        double current_phase = wrap_angle(theta_station - theta_ship);
        double phase_err_deg = (current_phase - target_phase) * 180.0 / PI;

        // Check Earth crash
        if (ship_r <= EARTH_RADIUS) {
            paused = true;
            snprintf(status_msg, sizeof(status_msg), "CRITICAL: SPACECRAFT IMPACTED EARTH! Press [Q] to exit.");
        }

        // --- 4. RENDER ASCII RADAR BUFFER ---
        char grid[MAP_H][MAP_W + 1];
        for (int y = 0; y < MAP_H; y++) {
            memset(grid[y], ' ', MAP_W);
            grid[y][MAP_W] = '\0';
        }

        double max_view_r = r_target * 1.22;
        int sx, sy;

        // Draw target station orbit ring
        for (int a = 0; a < 72; a++) {
            double ang = (2.0 * PI * a) / 72.0;
            world_to_screen(r_target * cos(ang), r_target * sin(ang), max_view_r, &sx, &sy);
            if (sx >= 0 && sx < MAP_W && sy >= 0 && sy < MAP_H) {
                grid[sy][sx] = '.';
            }
        }

        // Draw Earth at center
        int cx = MAP_W / 2;
        int cy = MAP_H / 2;
        if (cy > 0 && cy < MAP_H - 1 && cx > 2 && cx < MAP_W - 3) {
            grid[cy - 1][cx - 1] = '/'; grid[cy - 1][cx] = '-'; grid[cy - 1][cx + 1] = '\\';
            grid[cy][cx - 2]     = '('; grid[cy][cx]     = 'E'; grid[cy][cx + 2]     = ')';
            grid[cy + 1][cx - 1] = '\\'; grid[cy + 1][cx] = '_'; grid[cy + 1][cx + 1] = '/';
        }

        // Draw Target Station ('S')
        world_to_screen(station.position.x, station.position.y, max_view_r, &sx, &sy);
        if (sx >= 0 && sx < MAP_W && sy >= 0 && sy < MAP_H) {
            grid[sy][sx] = 'S';
        }

        // Draw Player Spacecraft ('^')
        world_to_screen(ship.position.x, ship.position.y, max_view_r, &sx, &sy);
        if (sx >= 0 && sx < MAP_W && sy >= 0 && sy < MAP_H) {
            grid[sy][sx] = '^';
        }

        // --- 5. DRAW FRAME (Cursor Home \033[H prevents flicker) ---
        printf("\033[H");
        printf("=========================================================================================\n");
        printf(" ORBITAL RENDEZVOUS TUI PROTOTYPE   |   TIME: %02d:%02d:%02d   |   WARP: %dx %s\n",
               (int)(sim_time / 3600), ((int)sim_time / 60) % 60, (int)sim_time % 60,
               warp, paused ? "[PAUSED]" : "        ");
        printf("=========================================================================================\n");

        // Print Radar side-by-side with Telemetry HUD
        for (int y = 0; y < MAP_H; y++) {
            printf("|%s| ", grid[y]);

            switch (y) {
                case 1:  printf("\033[1;36m--- SPACECRAFT TELEMETRY ---\033[0m"); break;
                case 2:  printf("Altitude:     %9.2f km", ship_alt); break;
                case 3:  printf("Velocity:     %9.2f m/s", ship_spd); break;
                case 4:  printf("Orbit Type:   %s", valid_orbit ? orbit.orbit_type : "ESCAPE/INVALID"); break;
                case 5:
                    if (valid_orbit)
                        printf("Apoapsis:     %9.2f km", (orbit.apoapsis_radius - EARTH_RADIUS) / 1000.0);
                    else
                        printf("Apoapsis:     ---");
                    break;
                case 6:
                    if (valid_orbit)
                        printf("Periapsis:    %9.2f km", (orbit.periapsis_radius - EARTH_RADIUS) / 1000.0);
                    else
                        printf("Periapsis:    ---");
                    break;
                case 7:
                    if (valid_orbit)
                        printf("Eccentricity: %9.5f", orbit.eccentricity);
                    else
                        printf("Eccentricity: ---");
                    break;
                case 9:  printf("\033[1;33m--- RENDEZVOUS & PHASE ---\033[0m"); break;
                case 10: printf("Station Dist: %9.2f km", dist_km); break;
                case 11: printf("Rel Speed:    %9.2f m/s", rel_spd); break;
                case 12: printf("Current Phase:%+9.2f deg", current_phase * 180.0 / PI); break;
                case 13: printf("Target Phase: %+9.2f deg", target_phase * 180.0 / PI); break;
                case 14:
                    if (fabs(phase_err_deg) < 2.0 && !hohmann_active)
                        printf("\033[1;32mPhase Error:  %+9.2f deg [WINDOW OPEN]\033[0m", phase_err_deg);
                    else
                        printf("Phase Error:  %+9.2f deg              ", phase_err_deg);
                    break;
                case 16: printf("\033[1;35m--- FLIGHT CONTROLS ---\033[0m"); break;
                case 17: printf("[W / S] Prograde / Retrograde (±10 m/s)"); break;
                case 18: printf("[I / K] Fine RCS Trim         (±1 m/s)"); break;
                case 19: printf("[H]     Execute Hohmann Transfer Burn"); break;
                case 20: printf("[. / ,] Time Warp Up / Down"); break;
                case 21: printf("[P]     Pause / Resume"); break;
                case 22: printf("[Q]     Quit Simulation"); break;
                case 24: printf("Legend: (E)=Earth  ^=Ship  S=Station"); break;
                default: break;
            }
            printf("\033[K\n"); // Clear rest of line to prevent ghost characters
        }

        printf("=========================================================================================\n");
        printf("STATUS: %s\033[K\n", status_msg);
        fflush(stdout);

        usleep(50000); // ~20 FPS UI refresh
    }

    return 0;
}
