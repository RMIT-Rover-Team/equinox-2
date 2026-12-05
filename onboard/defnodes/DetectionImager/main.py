#!/usr/bin/env python3

# Import your channel type(s)
from DEFCOM import ChannelTransactional
#from DEFCOM import ChannelMulticast
#from DEFCOM import ChannelLossyCast

import cv2
import sys
import threading

class microCam:
    def __init__(self, path):
        # Open up the camera
        self.cap = cv2.VideoCapture(sys.argv[1])
        self.cap.set(cv2.CAP_PROP_FRAME_WIDTH, 1920)
        self.cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 1080)

        self.lastFrame = None

        self.lock = threading.Lock()

        self.t = threading.Thread(target=self.cameraThread)
        self.t.start()

        self.channel = ChannelTransactional.ServerChannel("COMFILES/Microscope.defcom", self.messageHandler)
        print("Established Microscope Channel")
        

    def messageHandler(self,request, response):
            response.setChar("lightSequence", request.getChar("lightSequence"))
            with self.lock:
                oframe = cv2.cvtColor(cv2.resize(self.lastFrame, (1920, 1080)), cv2.COLOR_BGR2RGB)
            print(len(oframe.tobytes()))
            response.setBytes("image", oframe.tobytes())



        

    def cameraThread(self):
        while True:
            ret, frame = self.cap.read()
            if ret:
                with self.lock:
                    self.lastFrame = frame

    def run(self):
        self.channel.start()
    

if __name__ == "__main__":
    # Make sure we were provided the camera path
    if len(sys.argv) != 2:
        print("Usage: python3 main.py <camera path>")
        print("Example: python3 main.py /dev/video0")
        exit(1)

    app = microCam(sys.argv[1])
    app.run()

    
    

    

    

    

