# An example process
from AbstractProcess import AbstractProcess
from DEFCOM import ChannelLossyCast
import time
import Config

"""
Equinox 2 Monothread application V1.0

Authors:
- Kaelan Grainger (MegaKG)

"""
ColourConfig = {
    "SAFE":(255,255,255),
    "MOTION":(0,0,255),
    "AUTO_PREP":(0,255,255),
    "AUTO":(0,255,0),
    "LOCKED":(255,255,0),
    "CONFLICT":(255,0,255),
    "ERROR":(255,0,0)
}


class MiniStatusProcess(AbstractProcess):
    def __init__(self) -> None:

        # Start the listener for drive
        self.statusChannel = ChannelLossyCast.LossyCastPublisher("COMFILES/MiniStatusIndicator.defcom")
        print("Established MiniStatus Channel")



    def run(self) -> None:
        
        while True:
            outgoing = self.statusChannel.getNewMessageObject()
            COLOUR = ColourConfig["SAFE"]

            # Check the status of the rover
            if (self.globalProcessDict["MiniDrive"].Enabled):
                if (abs(self.globalProcessDict["MiniDrive"].leftSetSpeed) > 1.0) or (abs(self.globalProcessDict["MiniDrive"].rightSetSpeed) > 1.0):
                    COLOUR = ColourConfig["MOTION"]
                else:
                    COLOUR = ColourConfig["SAFE"]
            else:
                COLOUR = ColourConfig["LOCKED"]

            outgoing.setChar("R",COLOUR[0].to_bytes(1))
            outgoing.setChar("G",COLOUR[1].to_bytes(1))
            outgoing.setChar("B",COLOUR[2].to_bytes(1))

            print("Set Mini Status to: ",COLOUR)

            self.statusChannel.publish(outgoing)


            time.sleep(0.5)

            
