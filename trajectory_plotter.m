data = readtable("trajectory.csv");

figure;
hold on;

% Draw Earth
theta = linspace(0, 2*pi, 300);
R = 6371000;

earth_x = R * cos(theta);
earth_y = R * sin(theta);

fill(earth_x, earth_y, [0.3 0.6 0.9], ...
    'EdgeColor', 'none');

%Draw spacecraft trajectory
plot(data.X_Position, data.Y_Position, ...
    'r-', 'LineWidth', 1.5);

% Mark starting position
plot(data.X_Position(1), data.Y_Position(1), ...
    'go', 'MarkerFaceColor', 'g');

plot(data.X_Velocity, data.Y_Velocity, ...
    'go', 'MarkerFaceColor', 'g');

plot(0, 0, 'ko', ...
    'MarkerFaceColor', 'k', 'MarkerSize', 7);

plot(data.X_Position(1), data.Y_Position(1), ...
    'go', 'MarkerFaceColor', 'g', 'MarkerSize', 8);


axis equal;
grid on;

xlabel('X Position (m)');
ylabel('Y Position (m)');
title('Spacecraft Orbital Trajectory');

legend('Earth', 'Trajectory', 'Starting Position');