# equinox-2
Codebase for RMIT Rover Team's Equinox 2 rover.


## Installation
### Dependencies
- SDLv2
- python3
- python3-pip
- python3-venv
- make
- cmake
- gcc
- g++
- build-essential
- git
- "rmit-lib-DEFCOM"

```bash
sudo apt install libsdl2-dev python3 python3-pip python3-venv make cmake gcc g++ build-essential git
```

### DEFCOM
Fetch DEFCOM From the repository
```bash
git clone https://github.com/rmit-robotics/DEFCOM.git
```

Install DEFCOM
```bash
cd DEFCOM
sudo bash install.sh
```

## File Structure

### basestation
- `frontend` - The Frontend Code
- `backend` - The Backend Code
- `defnodes` - Any Basestation side supporting nodes (e.g. XBox Controller, Arm IK)
- `independent-controls` - Self Contained controls if backend is not available

### onboard
- `defnodes` - Any Onboard side supporting nodes (usually linking to hardware control)
- `hardware-interfaces` - The actual code that interfaces with the hardware, imported by nodes above.
- `tuis` - Text based control importing the hardware interfaces above for emergency control / manual testing

### hardwareFakes
Contains nodes that mimic the behaviour of those in the onboard directory. Useful for testing without the rover.