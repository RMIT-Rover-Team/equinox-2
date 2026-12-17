#!/usr/bin/env python3

# Import your channel type(s)
from DEFCOM import ChannelTransactional
#from DEFCOM import ChannelMulticast
#from DEFCOM import ChannelLossyCast


import tkinter as tk
from tkinter import ttk
from PIL import Image, ImageTk
import io
import numpy as np


class ImageViewer:
    def __init__(self, root):
        self.root = root
        self.root.title("Remote Camera")

        ttk.Button(
            root,
            text="Request Image",
            command=self.get_image
        ).pack(pady=10)

        self.image_label = ttk.Label(root)
        self.image_label.pack(fill="both", expand=True)

        self.tk_image = None

        # Create the channel
        self.channel = ChannelTransactional.ClientChannel("COMFILES/Microscope.defcom")

    def request_image(self):
        msg = self.channel.getNewRequestObject()
        msg.setChar("lightSequence", b'1')
        
        result = self.channel.request(msg)

        frame = np.frombuffer(result.getBytes('image'), dtype=np.uint8)
        print("Got Bytes: ", len(result.getBytes('image')))
        frame = frame.reshape((1080, 1920, 3))

        return frame

    def get_image(self):
        try:
            image_arr = self.request_image()

            image = Image.fromarray(image_arr)

            self.tk_image = ImageTk.PhotoImage(image)

            self.image_label.config(image=self.tk_image)

        except Exception as e:
            print(f"Failed to load image: {e}")

if __name__ == "__main__":
    root = tk.Tk()
    app = ImageViewer(root)
    root.mainloop()
