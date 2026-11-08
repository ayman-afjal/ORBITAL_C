#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include "vector2.h"
#include "physics.h"
#include "integrator.h"
#include "spacecraft.h"

#define EARTH_MU 3.986004418e14
#define EARTH_RADIUS 6371000.0
#define DEL_T 1.0  // Larger timestep or print every N steps for readable time progression

int main() {
    FILE *csv_file = fopen("trajectory.csv", "w");
    if (csv_file == NULL) {
        printf("Error: Could not open file for writing!\n");
        return 1;
    }

    fprintf(csv_file, "Step,X_Position,Y_Position,X_Velocity,Y_Velocity\n");
    
    Vector2 spacecraft_position = { EARTH_RADIUS + 400000.0, 0.0 }; // 400 km altitude
    Vector2 spacecraft_velocity = { 0.0, 7668.56 };                  // Circular orbital speed approx

    Spacecraft ship = { spacecraft_position, spacecraft_velocity };

    // Print ASCII Header
    printf("========================================\n");
    printf("           ORBITAL C\n");
    printf("       ORBITAL SIMULATOR\n");
    printf("========================================\n\n");
    printf("SIMULATION: CUSTOM ORBIT\n");
    printf("MODEL: EARTH TWO-BODY GRAVITY\n");
    printf("INTEGRATOR: NUMERICAL\n");
    printf("TIMESTEP: %.3f s\n\n", (double)DEL_T);

    printf("TIME       ALTITUDE      SPEED\n");
    printf("----------------------------------------\n");

    int total_steps = 50;
    double current_time = 0;

    for (int i = 0; i < total_steps; i++) {
        integrate(&ship, EARTH_MU, DEL_T);
        current_time += DEL_T;

        double E = calc_orbital_energy(ship.position, ship.velocity, EARTH_MU);
        double a = calc_semi_major_axis(E, EARTH_MU);
        double h = calc_angular_momentum(ship.position, ship.velocity);
        double e = calc_eccentricity(E, h, EARTH_MU);

        double radius = sqrt(ship.position.x * ship.position.x + ship.position.y * ship.position.y);
        double altitude = (radius - EARTH_RADIUS) / 1000.0; // in km
        double speed = sqrt(ship.velocity.x * ship.velocity.x + ship.velocity.y * ship.velocity.y);

        if (radius <= EARTH_RADIUS) {
            printf("\nSPACECRAFT IMPACT: EARTH\n");
            break;
        }

        // Print table row every 10 steps (or every step if desired)
        if (i % 10 == 0) {
            int hours = (int)(current_time / 3600);
            int minutes = (int)((current_time / 60)) % 60;
            int seconds = (int)current_time % 60;

            printf("%02d:%02d:%02d   %.3f km    %.2f m/s\n", 
                hours, minutes, seconds, altitude, speed);
        }

        fprintf(csv_file, "%d,%.2f,%.2f,%.2f,%.2f\n", 
            i, ship.position.x, ship.position.y, ship.velocity.x, ship.velocity.y);
    }

    fclose(csv_file);

    // Final Telemetry Summary Block
    double final_E = calc_orbital_energy(ship.position, ship.velocity, EARTH_MU);
    double final_a = calc_semi_major_axis(final_E, EARTH_MU);
    double final_h = calc_angular_momentum(ship.position, ship.velocity);
    double final_e = calc_eccentricity(final_E, final_h, EARTH_MU);
    double orbital_period = 2 * M_PI * sqrt(pow(final_a, 3) / EARTH_MU);

    printf("\nORBITAL TELEMETRY\n");
    printf("----------------------------------------\n");
    printf("Semi-major axis: %.3f km\n", final_a / 1000.0);
    printf("Eccentricity:    ~%.6f\n", final_e);
    printf("Orbital period:  %.2f s\n", orbital_period);
    printf("Specific energy: %.2e J/kg\n", final_E);
    printf("Angular momentum: %.2e m^2/s\n", final_h);
    printf("\nSIMULATION COMPLETE\n");
    printf("Data written successfully to trajectory.csv\n");

    return 0;
}