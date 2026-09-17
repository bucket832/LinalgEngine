import array
import linalg
import numpy as np
import random
import pytest

random.seed(1)


def test_ints_small_square():
    helper_test_assert(rows=10, squashed=10, columns=10, max=10)

def test_ints_small():
    helper_test_assert(rows=12, squashed=20, columns=30, max=10)

def test_ints_small():
    helper_test_assert(rows=10, squashed=10, columns=10, max=10)

def test_ints_small():
    helper_test_assert(rows=10, squashed=10, columns=10, max=10)



def helper_test_assert(rows, squashed, columns, max, integer=True):
    if integer==True:
        pass
    a = array.array('d', [int(random.random() * max) for i in range(rows*squashed)])
    b = array.array('d', [int(random.random() * max) for i in range(squashed*columns)])
    a_shape = array.array('i', [rows, squashed])
    b_shape = array.array('i', [squashed, columns])
    out_shape = array.array('i', [rows, columns])
    m_a = linalg.Matrix(a, a_shape)
    m_b = linalg.Matrix(b, b_shape)

    m_out = linalg.multiplyMatrix(m_a, m_b)

    np_a = np.array(a).reshape(rows, squashed)
    np_b = np.array(b).reshape(squashed, columns)

    np_out = np.dot(np_a, np_b)

    d_np_out = array.array('d', np_out.flatten())
    m_np_out = linalg.Matrix(d_np_out, out_shape)

    assert m_out == m_np_out




