clear; clc; close all;

% 1. Load simulation data
traj  = readtable('trajectory.csv');
burns = readtable('burns.csv');

% 2. Extract and convert units
x_km     = traj.X_Position / 1000;
y_km     = traj.Y_Position / 1000;
r_km     = hypot(x_km, y_km);
R_earth  = 6371.0;
alt_km   = r_km - R_earth;
speed_ms = hypot(traj.X_Velocity, traj.Y_Velocity);
time_hrs = traj.Time / 3600;

% Split trajectory by mission phase
idx0 = traj.Phase == 0; % Initial parking orbit
idx1 = traj.Phase == 1; % Hohmann transfer ellipse
idx2 = traj.Phase == 2; % Final circular orbit

% Burn coordinates and timestamps
bx = burns.X_Position / 1000;
by = burns.Y_Position / 1000;
bt = burns.Time / 3600;

% High-contrast color palette
c_earth  = [0.18, 0.45, 0.72];
c_init   = [0.00, 0.45, 0.74]; % Deep Blue
c_trans  = [0.85, 0.33, 0.10]; % Burnt Orange
c_target = [0.10, 0.58, 0.30]; % Emerald Green
c_burn1  = [0.95, 0.65, 0.05]; % Gold
c_burn2  = [0.55, 0.15, 0.65]; % Purple

% 3. Force clean light theme regardless of macOS Dark Mode
fig = figure('Name', 'Hohmann Transfer Mission Dashboard', ...
             'Color', 'w', ...
             'Position', [80, 80, 1380, 760]);
try
    theme(fig, 'light'); % R2025a+ dark-mode override
catch
end

tlo = tiledlayout(fig, 2, 2, 'TileSpacing', 'compact', 'Padding', 'compact');
title(tlo, 'Orbital C — Hohmann Transfer Simulation (LEO to GEO)', ...
      'FontSize', 16, 'FontWeight', 'bold', 'Color', 'k');

% =========================================================================
% PANEL 1 (LEFT, SPANS BOTH ROWS): FULL 2D ORBITAL TRAJECTORY
% =========================================================================
ax1 = nexttile(tlo, [2, 1]);
hold(ax1, 'on'); grid(ax1, 'on'); axis(ax1, 'equal');
set(ax1, 'Color', 'w', 'XColor', 'k', 'YColor', 'k', ...
         'FontSize', 11, 'GridAlpha', 0.25, 'Box', 'on');

% Draw Earth
theta = linspace(0, 2*pi, 300);
fill(ax1, R_earth * cos(theta), R_earth * sin(theta), c_earth, ...
     'EdgeColor', [0.08, 0.25, 0.45], 'LineWidth', 1.2, ...
     'DisplayName', 'Earth (R = 6,371 km)');

% Draw orbital phases
plot(ax1, x_km(idx0), y_km(idx0), '-',  'Color', c_init,   'LineWidth', 2.2, ...
     'DisplayName', 'Phase 0: Initial LEO (400 km)');
plot(ax1, x_km(idx1), y_km(idx1), '--', 'Color', c_trans,  'LineWidth', 2.4, ...
     'DisplayName', 'Phase 1: Transfer Ellipse');
plot(ax1, x_km(idx2), y_km(idx2), '-',  'Color', c_target, 'LineWidth', 2.2, ...
     'DisplayName', 'Phase 2: Target GEO (35,786 km)');

% Draw Burn 1 & Burn 2 markers (full info in fixed legend)
plot(ax1, bx(1), by(1), 'p', 'MarkerSize', 15, 'MarkerFaceColor', c_burn1, ...
     'MarkerEdgeColor', 'k', 'LineWidth', 1.1, ...
     'DisplayName', sprintf('Burn 1 (Perigee, t = %.2f hr): %+.1f m/s', bt(1), burns.Delta_V(1)));

plot(ax1, bx(2), by(2), '^', 'MarkerSize', 12, 'MarkerFaceColor', c_burn2, ...
     'MarkerEdgeColor', 'k', 'LineWidth', 1.1, ...
     'DisplayName', sprintf('Burn 2 (Apogee, t = %.2f hr): %+.1f m/s', bt(2), burns.Delta_V(2)));

% Symmetrical axis padding
max_lim = max(r_km) * 1.15;
xlim(ax1, [-max_lim, max_lim]);
ylim(ax1, [-max_lim, max_lim]);
xlabel(ax1, 'X Position (km)', 'FontWeight', 'bold', 'Color', 'k');
ylabel(ax1, 'Y Position (km)', 'FontWeight', 'bold', 'Color', 'k');
title(ax1, 'Full Transfer Geometry', 'FontSize', 13, 'Color', 'k');

% Fixed legend position below the 2D trajectory plot
lgd = legend(ax1, 'Location', 'southoutside', 'NumColumns', 2, 'FontSize', 9.5);
set(lgd, 'Color', 'w', 'TextColor', 'k', 'EdgeColor', [0.7 0.7 0.7]);

% =========================================================================
% PANEL 2 (TOP RIGHT): ALTITUDE VS. MISSION TIME
% =========================================================================
ax2 = nexttile(tlo);
hold(ax2, 'on'); grid(ax2, 'on');
set(ax2, 'Color', 'w', 'XColor', 'k', 'YColor', 'k', ...
         'FontSize', 11, 'GridAlpha', 0.25, 'Box', 'on');

plot(ax2, time_hrs(idx0), alt_km(idx0), '-',  'Color', c_init,   'LineWidth', 2.2);
plot(ax2, time_hrs(idx1), alt_km(idx1), '--', 'Color', c_trans,  'LineWidth', 2.2);
plot(ax2, time_hrs(idx2), alt_km(idx2), '-',  'Color', c_target, 'LineWidth', 2.2);

xline(ax2, bt(1), ':', 'Color', [0.3 0.3 0.3], 'LineWidth', 1.3);
xline(ax2, bt(2), ':', 'Color', [0.3 0.3 0.3], 'LineWidth', 1.3);

text(ax2, bt(1) + 0.35, max(alt_km)*0.15, 'Burn 1', 'FontSize', 9.5, 'FontWeight', 'bold', 'Color', 'k');
text(ax2, bt(2) + 0.35, max(alt_km)*0.85, 'Burn 2', 'FontSize', 9.5, 'FontWeight', 'bold', 'Color', 'k');

xlim(ax2, [0, max(time_hrs)]);
ylim(ax2, [0, max(alt_km) * 1.12]);
ylabel(ax2, 'Altitude (km)', 'FontWeight', 'bold', 'Color', 'k');
title(ax2, 'Orbital Altitude vs. Time', 'FontSize', 13, 'Color', 'k');

% =========================================================================
% PANEL 3 (BOTTOM RIGHT): ORBITAL SPEED VS. MISSION TIME
% =========================================================================
ax3 = nexttile(tlo);
hold(ax3, 'on'); grid(ax3, 'on');
set(ax3, 'Color', 'w', 'XColor', 'k', 'YColor', 'k', ...
         'FontSize', 11, 'GridAlpha', 0.25, 'Box', 'on');

plot(ax3, time_hrs(idx0), speed_ms(idx0), '-',  'Color', c_init,   'LineWidth', 2.2);
plot(ax3, time_hrs(idx1), speed_ms(idx1), '--', 'Color', c_trans,  'LineWidth', 2.2);
plot(ax3, time_hrs(idx2), speed_ms(idx2), '-',  'Color', c_target, 'LineWidth', 2.2);

xline(ax3, bt(1), ':', 'Color', [0.3 0.3 0.3], 'LineWidth', 1.3);
xline(ax3, bt(2), ':', 'Color', [0.3 0.3 0.3], 'LineWidth', 1.3);

text(ax3, bt(1) + 0.4, max(speed_ms)*0.92, sprintf('Perigee Spike (+%.0f m/s)', burns.Delta_V(1)), ...
     'FontSize', 9.5, 'FontWeight', 'bold', 'Color', c_trans);
text(ax3, bt(2) + 0.4, speed_ms(end)*1.18, sprintf('Circularization (+%.0f m/s)', burns.Delta_V(2)), ...
     'FontSize', 9.5, 'FontWeight', 'bold', 'Color', c_target);

xlim(ax3, [0, max(time_hrs)]);
ylim(ax3, [0, max(speed_ms) * 1.12]);
xlabel(ax3, 'Mission Elapsed Time (hours)', 'FontWeight', 'bold', 'Color', 'k');
ylabel(ax3, 'Orbital Speed (m/s)', 'FontWeight', 'bold', 'Color', 'k');
title(ax3, 'Orbital Velocity Profile (Vis-Viva Effect)', 'FontSize', 13, 'Color', 'k');

linkaxes([ax2, ax3], 'x');
