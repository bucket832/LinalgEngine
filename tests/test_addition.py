import array
import linalg
import numpy as np
import random

random.seed(1)


def test_addMatrix_small_square():
    helper_test_assert(rows=10, columns=10, max=10)

def test_ints_small_rect():
    helper_test_assert(rows=10, columns=12, max=10)

def test_addMatrix_large_square():
    helper_test_assert(rows=1000, columns=1000, max=10)

def test_ints_large_rect():
    helper_test_assert(rows=1000, columns=1200, max=10)



def helper_test_assert(rows, columns, max):
    a = array.array('d', [int(random.random() * max) for i in range(rows*columns)])
    b = array.array('d', [int(random.random() * max) for i in range(rows*columns)])
    a_shape = array.array('i', [rows, columns])
    b_shape = array.array('i', [rows, columns])
    out_shape = array.array('i', [rows, columns])
    m_a = linalg.Matrix(a, a_shape)
    m_b = linalg.Matrix(b, b_shape)

    m_out = linalg.addMatrix(m_a, m_b)

    np_a = np.array(a).reshape(rows, columns)
    np_b = np.array(b).reshape(rows, columns)

    np_out = (np_a + np_b)

    d_np_out = array.array('d', np_out.flatten())
    m_np_out = linalg.Matrix(d_np_out, out_shape)

    assert m_out == m_np_out

