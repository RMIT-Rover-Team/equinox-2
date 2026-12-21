ffmpeg \                                                                                        
    -f v4l2 \                                                                                                         
    -input_format mjpeg \                                                                                             
    -framerate 30 \                                                                                                   
    -video_size 640x480 \                                                                                             
    -i /dev/video0 \                                                                                                  
    -an \                                                                                                             
    -c:v libx264 \                                                                                                    
    -preset ultrafast \                                    
    -tune zerolatency \
    -bf 0 \
    -g 15 \
    -b:v 800k \
    -maxrate 800k \
    -bufsize 200k \
    -pix_fmt yuv420p \
    -flush_packets 1 \
    -f mpegts \
    "udp://192.168.10.38:5000?pkt_size=1316" 
