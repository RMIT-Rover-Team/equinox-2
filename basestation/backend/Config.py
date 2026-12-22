"""
Config file for Equinox 2 Monothread application
"""

from Processes import DummyProcess
from Processes import DriveProcess
from Processes import ExcavatorProcess
from Processes import ScienceProcess
from Processes import IMUProcess
from Processes import HealthProcess
from Processes import StatusProcess
from Processes import PDBProcess

from Processes import MiniDriveProcess
from Processes import MiniStatusProcess

# Enter the objects that will be launched
# Format is: "ProcessName": [ ProcessObject, ArgsDict ]
# ArgsDict is a dictionary of arguments to be passed to the process
import sys
if len(sys.argv) < 2:
    print("Please provide the day, defaulting to drive")
    print("Valid options are:")
    print("\tdrive")
    print("\tarm")
    print("\texcavator")
    print("\tscience")

# Base Processes
Processes = {
    "Drive": (DriveProcess.DriveProcess, {"maxDriveSpeed": 200}),
    "IMU": (IMUProcess.IMUProcess, {}),
    "Health": (HealthProcess.HealthProcess, {}),
    "Status": (StatusProcess.StatusProcess, {}),
    "PDB": (PDBProcess.PDBProcess, {})
}

# Add additionals
if len(sys.argv) > 1:
    if sys.argv[1] == "excavator":
        Processes["Excavator"] = (ExcavatorProcess.ExcavatorProcess, {})

    elif sys.argv[1] == "science":
        Processes["Science"] = (ScienceProcess.ScienceProcess, {})
        Processes["MiniDrive"] = (MiniDriveProcess.MiniDriveProcess, {"maxDriveSpeed": 100})
        Processes["MiniStatus"] = (MiniStatusProcess.MiniStatusProcess, {})

WHEEL_RADIUS_M = 0.300/2
WHEEL_TRACK_WIDTH_M = 0.730