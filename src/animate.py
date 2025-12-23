# Import necessary modules for system interaction, math, file operations, warnings, platform detection, and plotting
import sys
import math as Math
import os
import warnings
import platform
import numpy as np
import matplotlib.pyplot as plt

# Define the path to the simulation data file
SIM_FILE = "src/sim.txt"
# Suppress warnings to avoid cluttering output
warnings.filterwarnings("ignore")

# Parse command-line arguments: seconds for simulation and mode (relative or uniform)
secs = int(sys.argv[1])
refreshes = secs * 50

# Read the simulation file to get particle labels and sizes
with open(SIM_FILE, "r") as input:
    labels = input.readline().strip().split()
    sizes_str = input.readline().strip().split()
labels = np.array(labels)
sizes = np.array(sizes_str, dtype=float)
input.close()

# Load the simulation data, skipping the first two lines, and remove the file
sim = np.loadtxt(SIM_FILE, skiprows=2)
os.remove(SIM_FILE)
# Calculate the jump in simulation steps for refreshing the animation
refresh_sim_jump = Math.ceil(sim.shape[0] / refreshes)
sim = sim[::refresh_sim_jump, :]

# Extract x, y, z coordinates from the simulation data
x_coords = sim[:, ::3]
y_coords = sim[:, 1::3]
z_coords = sim[:, 2::3]

# Set up the 3D plot figure and axes
fig = plt.figure()
fig.canvas.manager.set_window_title("Simulation")
ax = fig.add_subplot(projection="3d")

# Calculate sizes for plotting based on particle radii and graph dimensions
width, height = fig.get_size_inches()
graph_size_in = width * height
coord_maxes = sorted(
    [np.max(x_coords), np.max(y_coords), np.max(z_coords)], reverse=True
)
graph_size_si = coord_maxes[0] * coord_maxes[1]

for i in range(len(sizes)):
    sizes[i] = float((pow(sizes[i], 2) * np.pi) / graph_size_si) * graph_size_in * 1000

# Set axis limits and turn off axis display
ax.set_xlim(np.min(x_coords), np.max(x_coords))
ax.set_ylim(np.min(y_coords), np.max(y_coords))
ax.set_zlim(np.min(z_coords), np.max(z_coords))
ax.set_axis_off()

# Initialize scatter plot and color array for particles
scat = ax.scatter([], [], [])
colors = np.linspace(0, 1, int(sim.shape[1] / 3))

# Prompt user to navigate to the popup window
print("\nNAVIAGATE TO POPUP WINDOW TO VIEW SIMULATION\n")
plt.pause(10)
# Animate the simulation frame by frame
for i in range(0, sim.shape[0]):
    x_coords = sim[i, ::3]
    y_coords = sim[i, 1::3]
    z_coords = sim[i, 2::3]

    scat.remove()
    for labs in ax.texts:
        labs.remove()

    # Plot particles with size based on mode (relative or uniform)
    if sys.argv[2] == "relative":
        scat = ax.scatter(x_coords, y_coords, z_coords, c=colors, s=sizes)
    if sys.argv[2] == "uniform":
        scat = ax.scatter(x_coords, y_coords, z_coords, c=colors)

    # Add labels to each particle
    for i, label in enumerate(labels):
        ax.text(x_coords[i], y_coords[i], z_coords[i], label, ha="center", va="bottom")

    plt.pause(0.02)

# Close the plot after animation
plt.close()
