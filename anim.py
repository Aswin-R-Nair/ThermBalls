import numpy as np
import matplotlib.pyplot as plt
import pandas as pd

import matplotlib.animation as animation
from matplotlib import rcParams
rcParams['animation.ffmpeg_path'] = r'C:\Program Files\ImageMagick-7.0.11-Q16-HDRI\ffmpeg.exe'

df = pd.read_csv('data.txt')

fig = plt.figure()
ax = plt.axes(projection='3d')

ball, = ax.plot3D([],[],[], "og", markersize=2)


ax.set(xlim3d=[-5,5])
ax.set(ylim3d=[-5,5])
ax.set(zlim3d=[-5,5])

n = 100

xdat = df['x'].tolist()
ydat = df['y'].tolist()
zdat = df['z'].tolist()

def update(i):
    
    ball.set_data_3d(xdat[n*i:n*(i+1)], ydat[n*i:n*(i+1)], zdat[n*i:n*(i+1)])
    

    return ball
    
    

frame = int(len(df.index)/n)

interv = 1000/60

ani = animation.FuncAnimation(fig, update, frames=frame, interval=interv, blit=False)


plt.tight_layout()
plt.show()

# ani.save('animation.mp4', writer='ffmpeg', fps=60)
# print("Saved")