OrbitalElements orbit;

if (calculate_orbit(ship, EARTH_MU, EARTH_RADIUS, &orbit)) {

    printf("\nINITIAL ORBIT PREDICTION\n");
    printf("-------------------------------\n");

    printf("Specific energy: %.3e J/kg\n",
        orbit.specific_energy);

    printf("Angular momentum: %.3e m^2/s\n",
        orbit.angular_momentum);

    printf("Semi-major axis: %.3f km\n",
        orbit.semi_major_axis / 1000.0);

    printf("Eccentricity: %.6f\n",
        orbit.eccentricity);

    printf("Periapsis altitude: %.3f km\n",
        orbit.periapsis_altitude / 1000.0);

    printf("Apoapsis altitude: %.3f km\n",
        orbit.apoapsis_altitude / 1000.0);

    printf("Orbital period: %.2f seconds\n",
        orbit.orbital_period);

} else {
    printf("Could not calculate a bound elliptical orbit.\n");
}