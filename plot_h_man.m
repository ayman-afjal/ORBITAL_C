clear; clc; close all;

% =========================================================================
% 0. FILE SAFETY & DATA LOADING
% =========================================================================
if ~isfile('trajectory.csv') || ~isfile('burns.csv')
    error(['CSV files not found. Please ensure ''trajectory.csv'' and ' ...
           '''burns.csv'' are in your current MATLAB working folder (pwd).']);
end

% Load simulation data
traj = readtable('trajectory.csv');
burns = readtable('burns.csv');

% Convert meters to kilometers
km = 1e-3;
R_earth = 6371.0;
x_ship = traj.X_Position * km;
y_ship = traj.Y_Position * km;
x_stat = traj.Station_X * km;
y_stat = traj.Station_Y * km;
sep_km = traj.Separation * km;
time_hr = traj.Time / 3600.0;

% Separate trajectory by mission phase
p0 = traj.Phase == 0;
p1 = traj.Phase == 1;
p2 = traj.Phase == 2;

% =========================================================================
% 1. FIGURE & LAYOUT INITIALIZATION
% =========================================================================
fig = figure('Name', 'Hohmann Rendezvous Simulation Animation', ...
             'Color', 'w', ...
             'Position', [100, 100, 1320, 560]);
t = tiledlayout(1, 2, 'TileSpacing', 'loose', 'Padding', 'compact');

% =========================================================================
% TILE 1: 2D Orbital Trajectory
% =========================================================================
ax1 = nexttile;
hold(ax1, 'on'); grid(ax1, 'on'); axis(ax1, 'equal');
set(ax1, 'Color', [0.98 0.98 0.99], 'XColor', [0.15 0.15 0.15], ...
         'YColor', [0.15 0.15 0.15], 'GridColor', [0.8 0.8 0.8], ...
         'GridAlpha', 0.6, 'FontSize', 10);

% Plot Earth
theta = linspace(0, 2*pi, 300);
fill(ax1, R_earth * cos(theta), R_earth * sin(theta), [0.22 0.52 0.85], ...
    'EdgeColor', [0.1 0.3 0.6], 'LineWidth', 1.2, 'DisplayName', 'Earth');

% Plot faint background ghost trajectories for full mission context
plot(ax1, x_stat, y_stat, '--', 'Color', [0.7 0.7 0.7], 'LineWidth', 1.0, 'HandleVisibility', 'off');
plot(ax1, x_ship(p0), y_ship(p0), 'Color', [0.7 0.9 0.7], 'LineWidth', 1.0, 'HandleVisibility', 'off');
plot(ax1, x_ship(p1), y_ship(p1), 'Color', [0.98 0.8 0.7], 'LineWidth', 1.0, 'HandleVisibility', 'off');
plot(ax1, x_ship(p2), y_ship(p2), 'Color', [0.85 0.75 0.95], 'LineWidth', 1.0, 'HandleVisibility', 'off');

% Plot Burn & Station Markers (Static reference)
b1_x = burns.X_Position(1) * km; b1_y = burns.Y_Position(1) * km;
b2_x = burns.X_Position(2) * km; b2_y = burns.Y_Position(2) * km;
s1_x = burns.Station_X(1) * km;  s1_y = burns.Station_Y(1) * km;
plot(ax1, b1_x, b1_y, '^', 'MarkerSize', 8, 'MarkerFaceColor', [0.9 0.15 0.15], 'MarkerEdgeColor', 'k', 'DisplayName', 'Burn 1 (Departure)');
plot(ax1, b2_x, b2_y, 's', 'MarkerSize', 8, 'MarkerFaceColor', [0.15 0.8 0.25], 'MarkerEdgeColor', 'k', 'DisplayName', 'Burn 2 (Rendezvous)');
plot(ax1, s1_x, s1_y, 'o', 'MarkerSize', 7, 'MarkerFaceColor', [1.0 0.82 0.1], 'MarkerEdgeColor', 'k', 'DisplayName', 'Station @ Burn 1');

% Dynamic Handles for Live Animation
h_trail     = plot(ax1, x_ship(1), y_ship(1), 'Color', [0.1 0.5 0.8], 'LineWidth', 2.0, 'DisplayName', 'Active Trajectory');
h_ship_curr = plot(ax1, x_ship(1), y_ship(1), 'ro', 'MarkerSize', 7, 'MarkerFaceColor', 'r', 'DisplayName', 'Spacecraft');
h_stat_curr = plot(ax1, x_stat(1), y_stat(1), 'ko', 'MarkerSize', 7, 'MarkerFaceColor', [1.0 0.82 0.1], 'DisplayName', 'Target Station');

max_lim = max(hypot(x_stat, y_stat)) * 1.25;
xlim(ax1, [-max_lim, max_lim]);
ylim(ax1, [-max_lim, max_lim]);
ax1.XAxis.Exponent = 0;
ax1.YAxis.Exponent = 0;
xlabel(ax1, 'X Position (km)', 'FontWeight', 'bold', 'Color', 'k');
ylabel(ax1, 'Y Position (km)', 'FontWeight', 'bold', 'Color', 'k');
title(ax1, '2D Orbital Rendezvous Animation', 'FontSize', 13, 'FontWeight', 'bold', 'Color', 'k');
lgd1 = legend(ax1, 'Location', 'northwest', 'FontSize', 8.5);
set(lgd1, 'Color', 'w', 'TextColor', 'k', 'EdgeColor', [0.75 0.75 0.75]);

% =========================================================================
% TILE 2: Relative Separation Over Time
% =========================================================================
ax2 = nexttile;
hold(ax2, 'on'); grid(ax2, 'on');
set(ax2, 'Color', [0.98 0.98 0.99], 'XColor', [0.15 0.15 0.15], ...
         'YColor', [0.15 0.15 0.15], 'GridColor', [0.8 0.8 0.8], ...
         'GridAlpha', 0.6, 'FontSize', 10);

% Ghost reference line for full distance profile
plot(ax2, time_hr, sep_km, '-', 'Color', [0.8 0.8 0.8], 'LineWidth', 1.5, 'DisplayName', 'Full Profile');

% Dynamic progress line and marker for separation
h_sep_progress = plot(ax2, time_hr(1), sep_km(1), '-', 'Color', [0.12 0.35 0.85], 'LineWidth', 2.2, 'DisplayName', 'Elapsed Distance');
h_sep_curr     = plot(ax2, time_hr(1), sep_km(1), 'ro', 'MarkerSize', 6, 'MarkerFaceColor', 'r', 'HandleVisibility', 'off');

% Vertical burn lines
t_b1 = burns.Time(1) / 3600.0;
t_b2 = burns.Time(2) / 3600.0;
xline(ax2, t_b1, '--', 'Burn 1', 'Color', [0.85 0.15 0.15], 'LineWidth', 1.3, ...
      'LabelVerticalAlignment', 'top', 'LabelHorizontalAlignment', 'left', 'FontWeight', 'bold', 'HandleVisibility', 'off');
xline(ax2, t_b2, '--', 'Burn 2', 'Color', [0.1 0.6 0.2], 'LineWidth', 1.3, ...
      'LabelVerticalAlignment', 'top', 'LabelHorizontalAlignment', 'right', 'FontWeight', 'bold', 'HandleVisibility', 'off');

ylim(ax2, [0, max(sep_km) * 1.1]);
xlim(ax2, [min(time_hr), max(time_hr)]);
ax2.YAxis.Exponent = 0;
xlabel(ax2, 'Mission Elapsed Time (hours)', 'FontWeight', 'bold', 'Color', 'k');
ylabel(ax2, 'Separation Distance (km)', 'FontWeight', 'bold', 'Color', 'k');
title(ax2, 'Spacecraft to Station Separation Distance', 'FontSize', 13, 'FontWeight', 'bold', 'Color', 'k');
lgd2 = legend(ax2, 'Location', 'northeast', 'FontSize', 9.5);
set(lgd2, 'Color', 'w', 'TextColor', 'k', 'EdgeColor', [0.75 0.75 0.75]);

% =========================================================================
% 2. ANIMATION EXECUTION LOOP
% =========================================================================
num_points = length(time_hr);
skip_rate = max(1, floor(num_points / 400)); % Samples down to ~400 frames for smooth playback

record_video = false; % Toggle true if you want to export an MP4 file
if record_video
    v = VideoWriter('hohmann_rendezvous_animation.mp4', 'MPEG-4');
    v.FrameRate = 30;
    open(v);
end

disp('Starting animation... Close the figure window at any time to exit.');

for i = 1:skip_rate:num_points
    if ~ishandle(fig)
        break; % Safely break loop if user closed window
    end
    
    % Update spatial trajectory data (Tile 1)
    set(h_trail,     'XData', x_ship(1:i), 'YData', y_ship(1:i));
    set(h_ship_curr, 'XData', x_ship(i),   'YData', y_ship(i));
    set(h_stat_curr, 'XData', x_stat(i),   'YData', y_stat(i));
    
    % Update separation profile progress data (Tile 2)
    set(h_sep_progress, 'XData', time_hr(1:i), 'YData', sep_km(1:i));
    set(h_sep_curr,     'XData', time_hr(i),   'YData', sep_km(i));
    
    drawnow limitrate;
    
    if record_video
        writeVideo(v, getframe(fig));
    end
end

if record_video
    close(v);
    disp('Video saved successfully as hohmann_rendezvous_animation.mp4');
end