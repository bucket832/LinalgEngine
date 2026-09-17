import linalg
import array
import random
import time
import numpy as np


a = array.array('d', [random.random() for i in range(1000000)])
b = array.array('d', [random.random() for i in range(1000000)])
a_shape = array.array('i', [1000, 1000])
b_shape = array.array('i', [1000, 1000])
m_a = linalg.Matrix(a, a_shape)
m_b = linalg.Matrix(b, b_shape)


np_a = np.array(a).reshape(1000, 1000)
np_b = np.array(b).reshape(1000, 1000)

print("TRUTH: " + str(m_a == m_b))

start_time = time.perf_counter()

m_out = linalg.multiplyMatrix(m_a, m_b)

end_time = time.perf_counter()

m_a.printValues()
m_b.printValues()
m_out.printValues()

elapsed_time = end_time - start_time
print(f"LinAlg Execution time: {elapsed_time:.4f} seconds")





start_time = time.perf_counter()

np_out = np.dot(np_a, np_b)

end_time = time.perf_counter()




elapsed_time = end_time - start_time
print(f"Numpy Execution time: {elapsed_time:.4f} seconds")

