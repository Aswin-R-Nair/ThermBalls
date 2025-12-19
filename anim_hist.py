import numpy as np
from scipy.stats import maxwell
import matplotlib.pyplot as plt
import pandas as pd

import matplotlib.animation as animation
from matplotlib import rcParams
rcParams['animation.ffmpeg_path'] = r'C:\Program Files\ImageMagick-7.0.11-Q16-HDRI\ffmpeg.exe'

import functools

#Importing data from files
df = pd.read_csv('data.txt')
df2 = pd.read_csv('dat.txt')

#Setting up plot for balls/spheres
fig = plt.figure()
ax = fig.add_subplot(1,2,1,projection='3d')
ball, = ax.plot3D([],[],[], "og", markersize=2)

#Setting limits for 3d plot
ax.set(xlim3d=[-5,5])
ax.set(ylim3d=[-5,5])
ax.set(zlim3d=[-5,5])

#Number of balls
n = 200

#Initializing position data for balls
xdat = df['x'].tolist()
ydat = df['y'].tolist()
zdat = df['z'].tolist()

#Initializing histogram data
bins = [0,2,4,6,8,10,12]
hist_data = df2["bins"].tolist()

#Setting up histogram plot
ax = fig.add_subplot(1,2,2, aspect="auto")
_,_,bar_cont = ax.hist(bins[:-1], bins, weights=hist_data[:6], label="Velocity distribution")
ax.set_ylim(top=0.4)
ax.set_ylabel("P(v)")
ax.set_xlabel("v")

#Setting up maxwell dist plot
xval = np.linspace(0,12,100)
ax.plot(xval, maxwell.pdf(xval, scale=3.5), label="Maxwell-Boltzmann distribution")

ax.legend(loc="upper right", fontsize="small")


def update(i, bar_cont):
    
    #updates ball data
    ball.set_data_3d(xdat[n*i:n*(i+1)], ydat[n*i:n*(i+1)], zdat[n*i:n*(i+1)])

    #updating histogram data
    weight = hist_data[6*(i):6*(i+1)]
    fsum = sum(weight)
    for count, rect in zip(weight, bar_cont.patches):
        rect.set_height(count/(fsum*2))
    

    return ball, bar_cont.patches
    

#Setting up animate function
anim = functools.partial(update, bar_cont=bar_cont)
frame = int(len(df.index)/n)
interv = 1000/60

ani = animation.FuncAnimation(fig, anim, frames=frame, interval=interv, blit=False)


plt.tight_layout(pad = 2.5)
# plt.show()

ani.save('animation.mp4', writer='ffmpeg', fps=30)
print("Saved")