#!/usr/bin/python3

import json
import numpy as np
import matplotlib.pyplot as plt
import os
import sys

#wavelength starts from 380nm, the step is 20nm.
wavelength_start=380
wavelength_step=20

#specify the canvas size.
plt.figure(figsize=(80,60))

#loop to read all wavelength data.
wavelength=wavelength_start
for i in range(1,32):
    filename=f'wavelength_{i}.txt'
    print(filename)
    
    #load data to NumPy Array.
    data_array=np.loadtxt(filename)
    #convert to image.
    data_img=data_array.reshape(512,512)
    
    #create subplot at position i.
    plt.subplot(16,2,i)
    plt.imshow(data_img, cmap='gray')
    plt.axis('off')

    plt.title(f'{wavelength}nm')
    wavelength+=wavelength_step

plt.tight_layout()
plt.show()
sys.exit(0)


