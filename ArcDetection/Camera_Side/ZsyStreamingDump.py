#!/usr/bin/python3

import sys
import os
import socket
import time
import cv2
import numpy as np
import matplotlib.pyplot as plt
import struct

#set sdk root.
sys.path.insert(0,str("/home/Administrator/Mantis/SEE5-8820A-Arm64-V1.1.1T-ZKYCGS-20261125"))
from hsi_sdk.rawcap import RawCap, RawCapError

#network tcp data header struct.
width=800
height=600
channel=1
color_mode=1
pixel_len=0
#format string.
# ! represents for big-endian (network byte order).
# i represents for integer int, 4 bytes.
fmt='!iiiii'


#uint16 raw -> 8-bit gray 
def to_gray_u8(frame):
    a=np.asarray(frame,dtype=np.float32)
    s=a[::2,::2]
    lo,hi=np.percentile(s,[0.5,99.5])
    if hi <= lo:
        hi=lo+1.0
    scale=255.0/(hi-lo)
    return np.clip((a-lo)*scale,0,255).astype(np.uint8)

def brief_test():
    try:
        cap=RawCap(libdir=None,auto_start=True)
    except RawCapError as e:
        print(f'failed to open camera:',e)
        return 1

    print('librawcap:',RawCap.version(),'device:',cap.info())
    cap.set_mode('auto')
    cap.ae_tune()
    
    try:
        frame=cap.capture()
    except RawCapError as e:
        print('capture failed:',e)
        return -1
    print('frame type:', type(frame))
    print('frame size:', frame.size)
    print('frame.dtype=',frame.dtype);
    print('frame.shape=',frame.shape);
    print('frame.nbytes=',frame.nbytes);

    #convert to gray(8-bits)
    gray=to_gray_u8(frame)
    print('gray frame type:', type(gray))
    print('gray frame size:', gray.size)
    print('gray frame size:', len(gray))
    print('frame.dtype=',gray.dtype);
    print('frame.shape=',gray.shape);
    print('frame.nbytes=',gray.nbytes);
    #print(gray)
    cap.close()

    gray_bytes=frame.tobytes()
    print('after call .tobytes()')
    print(type(gray_bytes))
    print(gray_bytes[0])
    print(gray_bytes[1])
    print(gray_bytes[2])
    #plot.
    plt.imshow(gray,cmap='gray')
    plt.show()
    return 0


#tcp server.
def stream_data_to_client(host='0.0.0.0', port=12345):
    with socket.socket(socket.AF_INET,socket.SOCK_STREAM) as ser_socket:
        ser_socket.setsockopt(socket.SOL_SOCKET,socket.SO_REUSEADDR,1)
        ser_socket.bind((host,port))
        ser_socket.listen(5)
        print(f'Streaming Server started on {host}:{port}')

        while True:
            conn,addr=ser_socket.accept()
            with conn:
                print(f'Client Connected:{addr}')

                #######################################################
                try:
                    cap=RawCap(libdir=None,auto_start=True)
                except RawCapError as e:
                    print(f'failed to open camera:',e)
                    print('using sudo killall get_raw get_raw_sh to terminate daemon APPs.')
                
                print('librawcap:',RawCap.version(),'device:',cap.info())
                cap.set_mode('auto')
                cap.ae_tune()
    
                try:
                    counter=0
                    while True:
                        #capture one frame.
                        try:
                            frame=cap.capture()
                        except RawCapError as e:
                            print('capture failed:',e)

                        #make sure data is stored in continuous memory allocation.
                        if not frame.flags['C_CONTIGUOUS']:
                            frame=np.ascontiguousarray(frame)

                        #remote Qt widget does not support 16-bit display. it expects 8-bit.
                        #so convert to 8-bits gray here.
                        gray=to_gray_u8(frame)

                        #conver to bytes.
                        pixel_bytes=gray.tobytes()
                        pixel_len=len(pixel_bytes)
                       
                        print(f'pixel_len={pixel_len}')
                        first_10_bytes=pixel_bytes[:10]
                        hex_str=first_10_bytes.hex()
                        print('first 10 bytes: ', hex_str)

                        #pack header structure.
                        packed_header=struct.pack(fmt,width,height,channel,color_mode,pixel_len)
                        unpacked_header=struct.unpack(fmt,packed_header)
                        u_width,u_height,u_channel,u_color_mode,u_pixel_len=unpacked_header
                        print(f'Unpacked: {u_width}*{u_height}*{u_channel},{u_color_mode},{u_pixel_len}')

                        #data=f'Packet #{counter}: Timestamp={time.time()}\n'
                        #conn.sendall(data.encode('utf-8'))
                        conn.sendall(packed_header)
                        conn.sendall(pixel_bytes)
                        counter+=1
                        #time.sleep(1)
                except ConnectionResetError:
                    print(f'Client {addr} disconnected abruptly.')
                except BrokenPipeError:
                    print(f'Client {addr} closed the connection.')
if __name__ == "__main__":
    stream_data_to_client()
#    brief_test()
