#!/bin/bash
# General Build Tools
sudo apt install gcc g++ build-essential make cmake python3 python3-dev python3-venv python3-pip tmux git ffmpeg v4l-utils

# DEFCOM
git clone https://github.com/RMIT-Rover-Team/DEFCOM.git
cd DEFCOM
sudo bash install.sh
cd ..

# Bun
curl -fsSL https://bun.sh/install | bash

# XBox Drivers
sudo apt install libsdl2-dev

