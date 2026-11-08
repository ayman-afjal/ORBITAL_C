#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include "vector2.h"
#include "physics.h"
#include "integrator.h"
#include "spacecraft.h"

#define EARTH_MU 3.986004418e14
#define EARTH_RADIUS 6371000.0
#define DEL_T 0.1

int main() {
    
	FILE *csv_file = fopen("trajectory.csv", "w");
	
	if (csv_file == NULL) {
        printf("Error: Could not open file for writing!\n");
        return 1;
    }

    fprintf(csv_file, "Step,X_Position,Y_Position,X_Velocity,Y_Velocity\n");
    
    Vector2 spacecraft_position = {
        EARTH_RADIUS + 700000.0,
        0.0
    };

    Vector2 spacecraft_velocity = {
    	0,
    	10000.0
    };

    Spacecraft ship = {
    	spacecraft_position,
    	spacecraft_velocity
    };

    printf("Starting Simulation\n");
    for (int i = 0; i < 100000; i++) {  

	    integrate(&ship, EARTH_MU, DEL_T);
	 	
	 	//printf("New spacecraft state:\n");

	    //printf("Position:\n");
	    //printf("X: %.3f m\n", ship.position.x);
	    //printf("Y: %.3f m\n", ship.position.y);

	    //printf("\nVelocity:\n");
	    //printf("X: %.3f m/s\n", ship.velocity.x);
	    //printf("Y: %.3f m/s\n", ship.velocity.y);
	    double radius = sqrt(
		    ship.position.x * ship.position.x +
		    ship.position.y * ship.position.y
		);

		if (radius <= EARTH_RADIUS) {
		    printf("SPACECRAFT IMPACT: EARTH\n");
		    break;
		}
		// Removed the \n characters from the middle so it stays on one line
		//printf("\r[%d, %.2f, %.2f  ]", i, ship.position.x, ship.position.y); 

		//fflush(stdout);

		//usleep(50000);

		fprintf(csv_file, "%d,%.2f,%.2f,%.2f,%.2f\n",  
		    i,  
		    ship.position.x,  
		    ship.position.y,  
		    ship.velocity.x,  
		    ship.velocity.y
		);
	}

	fclose(csv_file);
	printf("Data written succesfully\n");
    return 0;
}