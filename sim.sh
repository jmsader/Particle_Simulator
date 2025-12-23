#!/bin/bash
# Exit immediately if any command fails
set -e

# Parse command-line options for steps, time step, animation seconds, and size mode
while getopts "s:t:a:m:" opt; do
    case $opt in
        s) steps="$OPTARG" ;;
        t) time_step="$OPTARG" ;;
        a) anim_sec="$OPTARG" ;;
        m) size_mode="$OPTARG" ;;
        *) echo "Usage: $0 -s <steps> -t <time_per_step> -a <animation_seconds> -m <size_mode>"; exit 1 ;;
    esac
done

# Check if all required options are provided
if [ -z "$steps" ] || [ -z "$time_step" ] || [ -z "$anim_sec" ] || [ -z "$size_mode" ]; then
    echo "Usage: $0 -s <steps> -t <time_per_step> -a <animation_seconds> -m <size_mode>"
    exit 1
fi

# Run the simulation executable with inputs and redirect output to sim.txt
./src/bin/simulate $steps $time_step < input_particles.txt > src/sim.txt
# Activate the Python virtual environment
source src/sim_env/bin/activate
# Run the animation script with animation seconds and size mode
python3 src/animate.py $anim_sec $size_mode
# Deactivate the virtual environment
deactivate