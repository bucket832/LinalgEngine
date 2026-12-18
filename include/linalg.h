#pragma once
#include <string>
#include <pybind11/pybind11.h>


namespace py = pybind11;

class Matrix {
    public:
        Matrix(py::buffer data_buf, py::buffer shape_buf);
        Matrix(int* shape_, int shape_length_);
        Matrix(int data_length, int* shape, int shape_length);
        void printValues();
        bool operator==(const Matrix& other); 
        int* shape;
        size_t shape_length;
        double* data;
        size_t data_length;
        std::string __str__();
        py::capsule data_capsule;
        py::capsule shape_capsule;
};

Matrix addMatrix(Matrix* first, Matrix* second);
Matrix naiveMatMul(Matrix* first, Matrix* second);
Matrix multiplyMatrix(Matrix* first, Matrix* second);
Matrix columnMajorMatMul(Matrix* first, Matrix* second);





