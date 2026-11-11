#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <unistd.h>
#include "vector2.h"
#include "physics.h"
#include "integrator.h"
#include "spacecraft.h"
#include "orbit.h"
#include "manuoevre.h"
#include "hoffman.h"

#define EARTH_MU 3.986004418e14
#define EARTH_RADIUS 6371000.0
#define DEL_T 1.0  // Timestep in seconds

// Helper to handle both prograde (+) and retrograde (-) delta-v safely
static void execute_hohmann_burn(Spacecraft *ship, double delta_v) {
    if (delta_v >= 0.0) {
        apply_impulsive_burn(ship, BURN_PROGRADE, delta_v);
    } else {
        apply_impulsive_burn(ship, BURN_RETROGRADE, fabs(delta_v));
    }
}

int main(void) {
    FILE *csv_file = fopen("trajectory.csv", "w");
    FILE *burn_file = fopen("burns.csv", "w");
    if (csv_file == NULL || burn_file == NULL) {
        printf("Error: Could not open CSV files for writing!\n");
        return 1;
    }

    // 1. Initialize Spacecraft (400 km altitude circular orbit)
    double r_initial = EARTH_RADIUS + 100000.0;
    double r_target  = EARTH_RADIUS + 7000000.0; 
    double circular_velocity = sqrt(EARTH_MU / r_initial);

    Vector2 spacecraft_position = { r_initial, 0.0 };
    Vector2 spacecraft_velocity = { 0.0, circular_velocity };
    Spacecraft ship = { spacecraft_position, spacecraft_velocity };
    OrbitalElements orbit;

    if (!calculate_orbit(ship, EARTH_MU, EARTH_RADIUS, &orbit)) {
        printf("Error: Could not calculate a valid initial orbit.\n");
        fclose(csv_file);
        fclose(burn_file);
        return 1;
    }

    // 2. Compute Hohmann Transfer Parameters
    h_burns burns;
    compute_hohmann_burns(&ship, EARTH_MU, r_target, &burns);

    double t_initial_orbit = orbit.orbital_period;
    double t_final_orbit   = 2.0 * M_PI * sqrt(pow(r_target, 3) / EARTH_MU);
    double t_burn1         = t_initial_orbit;          // Fire after 1 full initial orbit
    double t_burn2         = t_burn1 + burns.TOF;      // Fire at apogee after TOF
    double total_sim_time  = t_burn2 + t_final_orbit;  // Complete 1 full final orbit

    printf("=========================================\n");
    printf("HOHMANN TRANSFER MISSION PLAN\n");
    printf("-----------------------------------------\n");
    printf("Initial Altitude: %.2f km\n", (r_initial - EARTH_RADIUS) / 1000.0);
    printf("Target Altitude:  %.2f km\n", (r_target - EARTH_RADIUS) / 1000.0);
    printf("Burn 1 (Perigee): %+.2f m/s at t = %.2f s\n", burns.del_v1, t_burn1);
    printf("Burn 2 (Apogee):  %+.2f m/s at t = %.2f s\n", burns.del_v2, t_burn2);
    printf("Time of Flight:   %.2f s (%.2f hrs)\n", burns.TOF, burns.TOF / 3600.0);
    printf("=========================================\n\n");

    // CSV Headers (Phase: 0 = Initial, 1 = Transfer, 2 = Target)
    fprintf(csv_file, "Step,Time,Phase,X_Position,Y_Position,X_Velocity,Y_Velocity\n");
    fprintf(burn_file, "Burn_ID,Time,X_Position,Y_Position,Delta_V\n");

    // Log step 0
    fprintf(csv_file, "0,0.00,0,%.2f,%.2f,%.2f,%.2f\n",
            ship.position.x, ship.position.y, ship.velocity.x, ship.velocity.y);

    double current_time = 0.0;
    int step = 0;
    int phase = 0;
    bool burn1_done = false;
    bool burn2_done = false;

    printf("TIME       PHASE      ALTITUDE        SPEED\n");
    printf("--------------------------------------------------\n");

    // 3. Main Simulation Loop
    while (current_time < total_sim_time) {
        double dt = fmin(DEL_T, total_sim_time - current_time);

        // Trigger Burn 1 at end of initial parking orbit
        if (!burn1_done && current_time >= t_burn1) {
            execute_hohmann_burn(&ship, burns.del_v1);
            burn1_done = true;
            phase = 1;
            fprintf(burn_file, "1,%.2f,%.2f,%.2f,%.2f\n",
                    current_time, ship.position.x, ship.position.y, burns.del_v1);
            printf(">>> BURN 1 EXECUTED (%+.2f m/s) at t = %.1f s <<<\n", burns.del_v1, current_time);
        }

        // Trigger Burn 2 at apogee after Time of Flight
        if (burn1_done && !burn2_done && current_time >= t_burn2) {
            execute_hohmann_burn(&ship, burns.del_v2);
            burn2_done = true;
            phase = 2;
            fprintf(burn_file, "2,%.2f,%.2f,%.2f,%.2f\n",
                    current_time, ship.position.x, ship.position.y, burns.del_v2);
            printf(">>> BURN 2 EXECUTED (%+.2f m/s) at t = %.1f s <<<\n", burns.del_v2, current_time);
        }

        integrate(&ship, EARTH_MU, dt);
        current_time += dt;
        step++;

        double radius = hypot(ship.position.x, ship.position.y);
        double altitude = (radius - EARTH_RADIUS) / 1000.0;
        double speed = hypot(ship.velocity.x, ship.velocity.y);

        if (radius <= EARTH_RADIUS) {
            printf("\nSPACECRAFT IMPACT: EARTH\n");
            break;
        }

        if (step % 2000 == 0) {
            int hours = (int)(current_time / 3600);
            int minutes = (int)(current_time / 60) % 60;
            int seconds = (int)current_time % 60;
            printf("%02d:%02d:%02d   Phase %d    %9.3f km    %7.2f m/s\n",
                   hours, minutes, seconds, phase, altitude, speed);
        }

        // Downsample CSV slightly (every 10s) to keep MATLAB plotting fast while preserving full precision
        if (step % 10 == 0 || current_time >= total_sim_time) {
            fprintf(csv_file, "%d,%.2f,%d,%.2f,%.2f,%.2f,%.2f\n",
                    step, current_time, phase,
                    ship.position.x, ship.position.y, ship.velocity.x, ship.velocity.y);
        }
    }

    fclose(csv_file);
    fclose(burn_file);

    // 4. Final Orbit Verification Telemetry
    double final_E = calc_orbital_energy(ship.position, ship.velocity, EARTH_MU);
    double final_a = calc_semi_major_axis(final_E, EARTH_MU);
    double final_h = calc_angular_momentum(ship.position, ship.velocity);
    double final_e = calc_eccentricity(final_E, final_h, EARTH_MU);

    printf("\nFINAL ORBIT TELEMETRY\n");
    printf("----------------------------------------\n");
    printf("Semi-major axis: %.3f km\n", final_a / 1000.0);
    printf("Eccentricity:    ~%.6f\n", final_e);
    printf("\nData written to trajectory.csv and burns.csv\n");

    return 0;
}
