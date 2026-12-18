#include "include/linalg.h"
#include <iomanip>
#include <string>
#include <iostream>
#include <stdexcept>

Matrix::Matrix(py::buffer data_buf, py::buffer shape_buf) {
    py::buffer_info data_info = data_buf.request();
    data = static_cast<double*>(data_info.ptr);
    data_length = data_info.size;
    py::buffer_info shape_info = shape_buf.request();
    shape = static_cast<int*>(shape_info.ptr);
    shape_length = shape_info.size;
    int expected_length = 1;
    for (int i = 0; i < shape_length; i++) {
        expected_length *= shape[i];
    }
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
                std::cout << std::setprecision(17) << data[(r * shape[1]) + c] << ", ";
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

bool Matrix::operator==(const Matrix& other) {
    double EPS = 0.001;
    if (shape_length != other.shape_length) {
        return false;
    }
    for (int i = 0; i < shape_length; i++) {
        if (shape[i] != other.shape[i]) {
            return false;
        }
    }
    for (int i = 0; i < data_length; i++) {
        if (std::abs(data[i] - other.data[i]) > EPS) {
            return false;
        }
    }
    return true;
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
    #pragma clang loop vectorize(disable)
    for (int i = 0; i < first->data_length; i++) {
        m.data[i] = first->data[i] + second->data[i];
    }
    return m;
}

Matrix naiveMatMul(Matrix* first, Matrix* second) {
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
            }
            m.data[(r*second->shape[1])+c] = squash_sum;
        }
    }
    return m;
}

Matrix columnMajorMatMul(Matrix* first, Matrix* second) {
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
            }
            m.data[(r*second->shape[1])+c] = squash_sum;
        }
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
    return m;
}






