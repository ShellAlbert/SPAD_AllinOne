#!/usr/bin/python3

import json
import numpy as np
import matplotlib.pyplot as plt

#read list object from file.
list_R=[]
with open("R.json","r",encoding="utf-8") as f:
    list_R=json.load(f)
print(f"data size={len(list_R)}")

#read list object from file.
list_G=[]
with open("G.json","r",encoding="utf-8") as f:
    list_G=json.load(f)
print(f"data size={len(list_G)}")


#read list object from file.
list_B=[]
with open("B.json","r",encoding="utf-8") as f:
    list_B=json.load(f)
print(f"data size={len(list_B)}")

#convert list to NumPy and reshapt it.
imgR=np.array(list_R).reshape((512,512))
imgG=np.array(list_G).reshape((512,512))
imgB=np.array(list_B).reshape((512,512))

plt.subplot(1,3,1)
plt.imshow(imgR, cmap='viridis')
plt.title('Image_R')
plt.axis('off')

plt.subplot(1,3,2)
plt.imshow(imgG, cmap='viridis')
plt.title('Image_G')
plt.axis('off')

plt.subplot(1,3,3)
plt.imshow(imgB, cmap='viridis')
plt.title('Image_B')
plt.axis('off')

plt.tight_layout()
plt.show()

