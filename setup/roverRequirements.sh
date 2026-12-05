#!/bin/bash
sudo apt install gcc g++ build-essential make cmake python3 python3-dev python3-venv python3-pip tmux git ffmpeg v4l-utils

git clone https://github.com/RMIT-Rover-Team/DEFCOM.git
cd DEFCOM
sudo bash install.sh
cd ..

curl https://sh.rustup.rs -sSf | sh

# Wiring Dependencies
sudo apt install gpiod libgpiod-dev
wget https://github.com/WiringPi/WiringPi/releases/download/v3.20/wiringpi_3.20_arm64.deb
sudo apt install ./wiringpi_3.20_arm64.deb

