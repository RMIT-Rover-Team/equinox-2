#!/usr/bin/env python3

# Import your channel type(s)
#from DEFCOM import ChannelTransactional
#from DEFCOM import ChannelMulticast
from DEFCOM import ChannelLossyCast
import serial
import sys

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: %s <port>" % sys.argv[0])
        sys.exit(1)

    channel = ChannelLossyCast.LossyCastPublisher("COMFILES/IMU.defcom")

    ser = serial.Serial(sys.argv[1], 115200)
    while True:
        line = ser.readline().decode("utf-8")
        try:
            sp = line.split(" ")

            message = channel.getNewMessageObject()

            # Message Format: "A X: -0.0526  Y: -0.2584  Z: 9.7436  m/s^2"
            message.setFloat("GyroX", 0)
            message.setFloat("GyroY", 0)
            message.setFloat("GyroZ", 0)
            message.setFloat("AccelX", float(sp[2]))
            message.setFloat("AccelY", float(sp[5]))
            message.setFloat("AccelZ", float(sp[8]))

            channel.publish(message)

        except Exception as e:
            print(e)
            