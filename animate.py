import sys
import os
import math
import random
import pandas as pd
import pygame

# --- 1. CONFIGURATION & COLOR PALETTE ---
WIDTH, HEIGHT = 1360, 680
FPS = 60

# Colors (Light Theme)
BG_COLOR = (250, 250, 252)
TEXT_COLOR = (30, 30, 30)
AXIS_COLOR = (120, 120, 130)
GRID_COLOR = (225, 225, 230)
EARTH_COLOR = (56, 132, 217)
EARTH_EDGE = (25, 75, 150)
STATION_COLOR = (255, 209, 25)
SHIP_COLOR = (230, 38, 38)≠
TRAIL_COLOR = (25, 128, 204)
SEPARATOR_LINE = (30, 90, 215)
PARTICLE_COLORS = [(255, 140, 0), (255, 69, 0), (255, 255, 100)]

# --- 2. LOAD DATA ---
if not os.path.exists('trajectory.csv') or not os.path.exists('burns.csv'):
    print("Error: 'trajectory.csv' or 'burns.csv' not found in the current directory.")
    sys.exit(1)

traj = pd.read_csv('trajectory.csv')
burns = pd.read_csv('burns.csv')

# Convert meters to kilometers
km = 1e-3
R_earth = 6371.0
x_ship = traj['X_Position'].values * km
y_ship = traj['Y_Position'].values * km
x_stat = traj['Station_X'].values * km
y_stat = traj['Station_Y'].values * km
sep_km = traj['Separation'].values * km
time_hr = traj['Time'].values / 3600.0
phases = traj['Phase'].values

# --- 3. PYGAME INITIALIZATION ---
pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Hohmann Rendezvous Simulation - Pygame Animation")
clock = pygame.time.Clock()
font_sm = pygame.font.SysFont("Arial", 11)
font_md = pygame.font.SysFont("Arial", 13)
font_bold = pygame.font.SysFont("Arial", 15, bold=True)
font_popup = pygame.font.SysFont("Arial", 16, bold=True)

# Define Viewports
rect_ax1 = pygame.Rect(70, 80, 530, 530)
rect_ax2 = pygame.Rect(710, 80, 580, 530)

max_coord = max(max(abs(x_stat)), max(abs(y_stat))) * 1.25
def world_to_screen_1(wx, wy):
    box_size = min(rect_ax1.width, rect_ax1.height) - 40
    sx = rect_ax1.x + rect_ax1.width / 2 + (wx / max_coord) * (box_size / 2)
    sy = rect_ax1.y + rect_ax1.height / 2 - (wy / max_coord) * (box_size / 2)
    return int(sx), int(sy)

t_min, t_max = time_hr.min(), time_hr.max()
sep_max = sep_km.max() * 1.1
def world_to_screen_2(t, sep):
    sx = rect_ax2.x + 60 + ((t - t_min) / (t_max - t_min)) * (rect_ax2.width - 80)
    sy = rect_ax2.y + rect_ax2.height - 50 - (sep / sep_max) * (rect_ax2.height - 80)
    return int(sx), int(sy)

num_frames = len(traj)
frame_step = max(1, int(num_frames / (15 * FPS))) 
current_index = 0
paused = False

# Particle System & Popup Banner state variables
particles = []
popup_message = ""
popup_timer = 0  # Frame counter for how long the popup stays visible

# --- 4. MAIN ANIMATION LOOP ---
running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        elif event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
                paused = not paused
            elif event.key == pygame.K_ESCAPE:
                running = False

    if not paused:
        prev_index = current_index
        current_index += frame_step
        if current_index >= num_frames:
            current_index = num_frames - 1

        # Check for Phase Transitions to trigger Burn Popups & Particles
        if current_index < num_frames:
            curr_phase = phases[current_index]
            prev_phase = phases[prev_index]
            if curr_phase != prev_phase:
                if curr_phase == 1:
                    popup_message = " BURN 1 COMPLETE: Transfer Ellipse Entered! "
                    popup_timer = 150  # Show for ~2.5 seconds at 60 FPS
                elif curr_phase == 2:
                    popup_message = " BURN 2 COMPLETE: Rendezvous Orbit Achieved! "
                    popup_timer = 150

    if popup_timer > 0:
        popup_timer -= 1

    screen.fill(BG_COLOR)

    # =====================================================================
    # DRAW TILE 1: 2D Orbital Trajectory
    # =====================================================================
    pygame.draw.rect(screen, (242, 242, 245), rect_ax1)
    pygame.draw.rect(screen, (180, 180, 190), rect_ax1, 1)

    # Grid lines & ticks for Tile 1
    steps = 4
    for i in range(-steps, steps + 1):
        val = (max_coord / steps) * i
        sx, _ = world_to_screen_1(val, 0)
        if rect_ax1.left <= sx <= rect_ax1.right:
            pygame.draw.line(screen, GRID_COLOR, (sx, rect_ax1.top), (sx, rect_ax1.bottom), 1)
            lbl = font_sm.render(f"{int(val)}", True, AXIS_COLOR)
            screen.blit(lbl, (sx - lbl.get_width() // 2, rect_ax1.bottom + 5))
        _, sy = world_to_screen_1(0, val)
        if rect_ax1.top <= sy <= rect_ax1.bottom:
            pygame.draw.line(screen, GRID_COLOR, (rect_ax1.left, sy), (rect_ax1.right, sy), 1)
            lbl = font_sm.render(f"{int(val)}", True, AXIS_COLOR)
            screen.blit(lbl, (rect_ax1.left - 45, sy - 6))

    # Draw Earth
    earth_center = world_to_screen_1(0, 0)
    box_size = min(rect_ax1.width, rect_ax1.height) - 40
    earth_radius_px = int((R_earth / max_coord) * (box_size / 2))
    pygame.draw.circle(screen, EARTH_COLOR, earth_center, earth_radius_px)
    pygame.draw.circle(screen, EARTH_EDGE, earth_center, earth_radius_px, 2)

    # Station Orbit & Active Trail
    station_orbit_points = [world_to_screen_1(x_stat[i], y_stat[i]) for i in range(num_frames)]
    if len(station_orbit_points) > 1:
        pygame.draw.aalines(screen, (160, 160, 160), True, station_orbit_points)

    if current_index > 0:
        trail_points = [world_to_screen_1(x_ship[i], y_ship[i]) for i in range(0, current_index + 1, max(1, frame_step))]
        if len(trail_points) > 1:
            pygame.draw.aalines(screen, TRAIL_COLOR, False, trail_points)

    ship_pos = world_to_screen_1(x_ship[current_index], y_ship[current_index])
    stat_pos = world_to_screen_1(x_stat[current_index], y_stat[current_index])

    # Trigger engine particle emitter during phase transitions
    if current_index < num_frames and phases[current_index] != phases[max(0, current_index - frame_step)] and not paused:
        prev_pos = world_to_screen_1(x_ship[max(0, current_index - 5)], y_ship[max(0, current_index - 5)])
        dx = ship_pos[0] - prev_pos[0]
        dy = ship_pos[1] - prev_pos[1]
        length = math.hypot(dx, dy)
        if length > 0:
            nx, ny = -dx / length, -dy / length
            for _ in range(12):
                particles.append({
                    'x': ship_pos[0], 'y': ship_pos[1],
                    'vx': nx * random.uniform(2.0, 4.0) + random.uniform(-1, 1),
                    'vy': ny * random.uniform(2.0, 4.0) + random.uniform(-1, 1),
                    'life': random.randint(20, 30),
                    'color': random.choice(PARTICLE_COLORS)
                })

    # Update and draw particles
    for p in particles[:]:
        p['x'] += p['vx']
        p['y'] += p['vy']
        p['life'] -= 1
        if p['life'] <= 0:
            particles.remove(p)
        else:
            pygame.draw.circle(screen, p['color'], (int(p['x']), int(p['y'])), max(1, int(p['life'] / 5)))

    # Draw Spacecraft & Station markers
    pygame.draw.circle(screen, STATION_COLOR, stat_pos, 6)
    pygame.draw.circle(screen, (0, 0, 0), stat_pos, 6, 1)
    pygame.draw.circle(screen, SHIP_COLOR, ship_pos, 5)
    pygame.draw.circle(screen, (0, 0, 0), ship_pos, 5, 1)

    # Labels for Tile 1
    title1 = font_bold.render("2D Orbital Rendezvous Animation", True, TEXT_COLOR)
    screen.blit(title1, (rect_ax1.x, rect_ax1.y - 28))
    xlab1 = font_md.render("X Position (km)", True, TEXT_COLOR)
    ylab1 = font_md.render("Y Position (km)", True, TEXT_COLOR)
    screen.blit(xlab1, (rect_ax1.centerx - xlab1.get_width() // 2, rect_ax1.bottom + 25))
    screen.blit(ylab1, (rect_ax1.left - 60, rect_ax1.centery - 30))

    # =====================================================================
    # DRAW TILE 2: Separation Distance Over Time
    # =====================================================================
    pygame.draw.rect(screen, (242, 242, 245), rect_ax2)
    pygame.draw.rect(screen, (180, 180, 190), rect_ax2, 1)

    for t_val in range(0, int(t_max) + 1, 2):
        sx, _ = world_to_screen_2(t_val, 0)
        if rect_ax2.left <= sx <= rect_ax2.right:
            pygame.draw.line(screen, GRID_COLOR, (sx, rect_ax2.top), (sx, rect_ax2.bottom), 1)
            lbl = font_sm.render(f"{t_val}h", True, AXIS_COLOR)
            screen.blit(lbl, (sx - lbl.get_width() // 2, rect_ax2.bottom + 5))

    for sep_val in range(0, int(sep_max), int(sep_max / 4) if sep_max > 0 else 1):
        _, sy = world_to_screen_2(0, sep_val)
        if rect_ax2.top <= sy <= rect_ax2.bottom:
            pygame.draw.line(screen, GRID_COLOR, (rect_ax2.left, sy), (rect_ax2.right, sy), 1)
            lbl = font_sm.render(f"{sep_val}", True, AXIS_COLOR)
            screen.blit(lbl, (rect_ax2.left - 45, sy - 6))

    full_profile = [world_to_screen_2(time_hr[i], sep_km[i]) for i in range(0, num_frames, max(1, frame_step))]
    if len(full_profile) > 1:
        pygame.draw.aalines(screen, (200, 200, 205), False, full_profile)

    if current_index > 0:
        active_profile = [world_to_screen_2(time_hr[i], sep_km[i]) for i in range(0, current_index + 1, max(1, frame_step))]
        if len(active_profile) > 1:
            pygame.draw.aalines(screen, SEPARATOR_LINE, False, active_profile)

    curr_graph_pos = world_to_screen_2(time_hr[current_index], sep_km[current_index])
    pygame.draw.circle(screen, SHIP_COLOR, curr_graph_pos, 5)

    t_b1 = burns['Time'].values[0] / 3600.0
    t_b2 = burns['Time'].values[1] / 3600.0
    bx1, _ = world_to_screen_2(t_b1, 0)
    bx2, _ = world_to_screen_2(t_b2, 0)
    pygame.draw.line(screen, (215, 40, 40), (bx1, rect_ax2.top), (bx1, rect_ax2.bottom), 1)
    pygame.draw.line(screen, (30, 160, 50), (bx2, rect_ax2.top), (bx2, rect_ax2.bottom), 1)

    title2 = font_bold.render("Spacecraft to Station Separation Distance", True, TEXT_COLOR)
    screen.blit(title2, (rect_ax2.x, rect_ax2.y - 28))
    xlab2 = font_md.render("Mission Elapsed Time (hours)", True, TEXT_COLOR)
    ylab2 = font_md.render("Separation Distance (km)", True, TEXT_COLOR)
    screen.blit(xlab2, (rect_ax2.centerx - xlab2.get_width() // 2, rect_ax2.bottom + 25))
    screen.blit(ylab2, (rect_ax2.left - 65, rect_ax2.centery - 30))

    # Top HUD Status Bar
    status_text = font_md.render(f"Time: {time_hr[current_index]:.2f} hrs  |  Separation: {sep_km[current_index]:.1f} km     [SPACE to Pause]", True, TEXT_COLOR)
    screen.blit(status_text, (WIDTH // 2 - status_text.get_width() // 2, 22))

    # =====================================================================
    # POPUP BANNER NOTIFICATION (Triggers when Burn completes/activates)
    # =====================================================================
    if popup_timer > 0:
        rendered_popup = font_popup.render(popup_message, True, (255, 255, 255))
        popup_width = rendered_popup.get_width() + 30
        popup_height = 36
        popup_x = WIDTH // 2 - popup_width // 2
        popup_y = 58
        
        # Draw background banner box with dark fill and clean border
        banner_rect = pygame.Rect(popup_x, popup_y, popup_width, popup_height)
        pygame.draw.rect(screen, (40, 40, 45), banner_rect, border_radius=6)
        pygame.draw.rect(screen, (230, 120, 30), banner_rect, 2, border_radius=6)
        
        # Blit text inside the banner
        screen.blit(rendered_popup, (popup_x + 15, popup_y + (popup_height - rendered_popup.get_height()) // 2))

    pygame.display.flip()
    clock.tick(FPS)

pygame.quit()
sys.exit()