import linalg
import array
import random
import numpy as np
from utility import stopwatch


a = array.array('d', [random.random() for i in range(1000000)])
b = array.array('d', [random.random() for i in range(1000000)])
a_shape = array.array('i', [1000, 1000])
b_shape = array.array('i', [1000, 1000])
m_a = linalg.Matrix(a, a_shape)
m_b = linalg.Matrix(b, b_shape)

np_a = np.array(a).reshape(1000, 1000)
np_b = np.array(b).reshape(1000, 1000)

def naive_python_addition(a: array.array, b: array.array):
    out = array.array('d', [0]*len(a))
    for i in range(len(a)):
        out[i] = a[i] + b[i]
    return out


p_out = stopwatch(naive_python_addition, "Naive Python", a, b)

m_out = stopwatch(linalg.addMatrix, "Linalg", m_a, m_b)

np_out = stopwatch(np.add, "Numpy", np_a, np_b)

m_np_out = linalg.Matrix(np_out, a_shape)
# print("Python validity: " + str(p_out == m_out))
print("Linalg validity: " + str(m_out == m_np_out))
