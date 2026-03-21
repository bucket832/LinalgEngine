#include "include/linalg.h"
#include <string>
#include <iostream>
#include <stdexcept>

Matrix::Matrix(py::buffer data_buf, py::buffer shape_buf) {
    py::print(shape_buf);
    py::buffer_info data_info = data_buf.request();
    data = static_cast<double*>(data_info.ptr);
    data_length = data_info.size;
    py::buffer_info shape_info = shape_buf.request();
    std::cout << "Shape type size " << shape_info.itemsize << "\n" << "Int size " << std::to_string(sizeof(int)) << "\n";
    shape = static_cast<int*>(shape_info.ptr);
    shape_length = shape_info.size;
    int expected_length = 1;
    for (int i = 0; i < shape_length; i++) {
        expected_length *= shape[i];
    }
    std::cout << expected_length << "\n";
    if (expected_length != data_length) {
        throw std::length_error("Input array size does not match projected size from shape");
        std::cout << "Expected Length " << expected_length << "\n";
        std::cout << "Actual Length " << data_length << "\n";
    }
}

Matrix::Matrix(int* shape_, int shape_length_) {
    shape_length = shape_length_;
    shape = new int[shape_length];
    int total_length = 1;
    for (int i = 0; i < shape_length; i++) {
        shape[i] = shape_[i];
        total_length *= shape[i];
    }
    data_length = total_length;
    data = new double[data_length];
    data_capsule = py::capsule(data);
    shape_capsule = py::capsule(shape);
}


std::string Matrix::__str__() {
    std::string shape_str = "(";
    for (int i = 0; i < shape_length; i++) {
        shape_str += std::to_string(shape[i]);
        if (i < shape_length - 1) {
            shape_str += ", ";
        }
    }
    shape_str += ")";
    return std::string("Matrix object with shape: " + shape_str);
}

void Matrix::printValues() {
    if (shape_length == 2) {
        for (size_t r = 0; r < std::min(10, shape[0]); r++) {
            std::cout << ("[");
            for (size_t c = 0; c < std::min(shape[1], 10); c++) {
                std::cout << data[(r * shape[1]) + c] << ", ";
            }
            std::cout << ("]\n");
        }
        std::cout << "\n";
    }
    else {
        for (size_t j = 0; j < std::min(shape[1], 10); j++) {
            std::cout << data[j] << ", ";
        }
        std::cout << ("\n");
    }
}


Matrix addMatrix(Matrix *first, Matrix *second) {
    if (first->shape_length != second->shape_length) {
        throw std::length_error("Input arrays shapes do not match");
    }
    for (int i = 0; i < first->shape_length; i++) {
        if (first->shape[i] != second->shape[i]) {
            throw std::length_error("Input arrays shapes do not match");
        }
    }
    Matrix m = Matrix(first->shape, first->shape_length);
    for (int i = 0; i < first->data_length; i++) {
        m.data[i] = first->data[i] + second->data[i];
    }
    return m;
} 



Matrix multiplyMatrix(Matrix* first, Matrix* second) {
    if (first->shape_length != second->shape_length && first->shape_length != 2) {
        throw std::length_error("Matrix dimensions incorrect (both must be 2 dimensional)");
    }
    if (first->shape[1] != second->shape[0]) {
        throw std::length_error("Matrix shapes incorrect (must match (a, b), (b, c))");
    }
    int squashed_dim = first->shape[1];
    int new_shape[2] = {first->shape[0], second->shape[1]};
    Matrix m = Matrix(new_shape, 2);
    for (int r = 0;  r < first->shape[0]; r++) {
        for (int c = 0;  c < second->shape[1]; c++) {
            double squash_sum = 0;
            for (int i = 0; i < squashed_dim; i++) {
                squash_sum += first->data[r*first->shape[1] + i] * second->data[i*second->shape[1] + c];
                // std::cout << first->data[r*first->shape[1] + i] << " " << second->data[i*second->shape[1] + c] << "\n";
            }
            // std::cout << "\n";
            m.data[(r*second->shape[1])+c] = squash_sum;
        }
    }
    return m;
}



