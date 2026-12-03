"""
Config file for Equinox 2 Monothread application
"""

from Processes import DummyProcess
from Processes import DriveProcess
from Processes import ExcavatorProcess
from Processes import IMUProcess
from Processes import HealthProcess
from Processes import StatusProcess

# Enter the objects that will be launched
# Format is: "ProcessName": [ ProcessObject, ArgsDict ]
# ArgsDict is a dictionary of arguments to be passed to the process 
Processes = {
    "Dummy": (DummyProcess.DummyProcess, {"a": 10}),
    "Drive": (DriveProcess.DriveProcess, {"maxDriveSpeed": 100}),
    "IMU": (IMUProcess.IMUProcess, {}),
    "Excavator": (ExcavatorProcess.ExcavatorProcess, {}),
    "Health": (HealthProcess.HealthProcess, {}),
    "Status": (StatusProcess.StatusProcess, {})
}

WHEEL_RADIUS_M = 0.300/2
WHEEL_TRACK_WIDTH_M = 0.730