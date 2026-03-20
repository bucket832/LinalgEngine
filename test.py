import linalg
import array
import time
import random



a = array.array('d', [random.random() for i in range(70000000)])
b = array.array('d', [random.random() for i in range(70000000)])
a_shape = array.array('i', [7,10000000])
b_shape = array.array('i', [7, 10000000])
m_a = linalg.Matrix(a, a_shape)
m_b = linalg.Matrix(b, b_shape)



start_time = time.perf_counter()

m_out = linalg.addMatrix(m_a, m_b)

end_time = time.perf_counter()


m_a.printValues()
m_b.printValues()
m_out.printValues()


elapsed_time = end_time - start_time
print(f"Execution time: {elapsed_time:.4f} seconds")


import numpy as np

np_a = np.array([random.random() for i in range(70000000)]).reshape((7, -1))
np_b = np.array([random.random() for i in range(70000000)]).reshape((7, -1))

print(np_a.shape)

start_time = time.perf_counter()

np_a += np_b

end_time = time.perf_counter()

elapsed_time = end_time - start_time
print(f"Numpy Execution time: {elapsed_time:.4f} seconds")

