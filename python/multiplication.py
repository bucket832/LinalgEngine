import linalg
import array
import random
import numpy as np
from utility import stopwatch


a = array.array('d', [random.random() for i in range(1000000)])
b = array.array('d', [random.random() for i in range(1000000)])
a_shape = array.array('i', [100, 10000])
b_shape = array.array('i', [10000, 100])
out_shape = array.array('i', [100, 100])
m_a = linalg.Matrix(a, a_shape)
m_b = linalg.Matrix(b, b_shape)

np_a = np.array(a).reshape(100, 10000)
np_b = np.array(b).reshape(10000, 100)


m_out = stopwatch(linalg.naiveMatMul, "Linalg row-major", m_a, m_b)
m_out = stopwatch(linalg.columnMajorMatMul, "Linalg column-major", m_a, m_b)


np_out = stopwatch(np.dot, "Numpy", np_a, np_b)





m_np_out = linalg.Matrix(np_out, out_shape)
# print("Python validity: " + str(p_out == m_out))
print("Linalg validity: " + str(m_out == m_np_out))
