#!/bin/bash
# Exit immediately if any command fails
set -e

# Change directory to the src folder
cd src
# Compile the main.cpp file into an executable named simulate in the bin directory
g++ main.cpp -o bin/simulate
# Create a Python virtual environment, trying python first then python3
python -m venv sim_env || python3 -m venv sim_env
# Activate the virtual environment
source sim_env/bin/activate
# Install Python dependencies from py_reqments.txt, trying pip first then pip3
pip install -r py_reqments.txt || pip3 install -r py_reqments.txt
# Deactivate the virtual environment
deactivate
# Change back to the parent directory
cd ..