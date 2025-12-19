import numpy as np
import matplotlib.pyplot as plt
import pandas as pd

df = pd.read_csv('data.txt')

xval = [i for i in range(len(df.index))]

plt.plot(xval, df['E'].tolist(), color="black")
plt.plot(xval, df['P'].tolist(), color="blue")
plt.plot(xval, df['K'].tolist(), color="red")

plt.show()