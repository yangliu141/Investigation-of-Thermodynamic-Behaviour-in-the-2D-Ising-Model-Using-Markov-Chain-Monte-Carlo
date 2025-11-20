import numpy as np
from scipy.stats import linregress

# Data for different lattice sizes L and their corresponding critical temperatures
y = np.array((2.3,2.295,2.29,2.28))
Ls = np.array((40,60,80,100))
x = 1.0/Ls

# Perform linear regression
lin = linregress(x, y)
a = lin.slope
r = lin.rvalue
Tcinf = lin.intercept
print("a = ",a,"\nR^2 = ",r**2,"\nTc(inf) = ",Tcinf)