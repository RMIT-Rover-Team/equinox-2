"https://superuser.com/questions/902800/how-to-limit-the-usb-bandwidth-a-device-can-allocate-on-linux"

```md
echo "options uvcvideo quirks=128" | sudo tee /etc/modprobe.d/uvcvideo.conf
sudo reboot
```
This command makes Linux not reserve all the usb bandwidth but instead request it.
