#!/bin/bash

# Configure PX4 SITL environment variables
# Assumes PX4-Autopilot is cloned in the user's home directory or a specific workspace
export PX4_ROOT_DIR=~/PX4-Autopilot

if [ -d "$PX4_ROOT_DIR" ]; then
    echo "Found PX4 Root: $PX4_ROOT_DIR"
    source $PX4_ROOT_DIR/Tools/simulation/gazebo-classic/setup_gazebo.bash $PX4_ROOT_DIR $PX4_ROOT_DIR/build/px4_sitl_default
    export ROS_DOMAIN_ID=0
    echo "PX4 SITL Environment Configured."
else
    echo "WARNING: PX4-Autopilot directory not found at $PX4_ROOT_DIR. Please update hooks/px4_sitl_bridge.sh"
fi