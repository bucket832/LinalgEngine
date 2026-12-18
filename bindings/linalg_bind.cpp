#include <pybind11/pybind11.h>
#include "include/linalg.h"

namespace py = pybind11;

PYBIND11_MODULE(linalg, m) {
    m.doc() = "linear algebra library!";

    py::class_<Matrix>(m, "Matrix")
        .def(py::init<py::buffer, py::buffer>())
        .def("__str__", &Matrix::__str__)
        .def("printValues", &Matrix::printValues)
        .def("__eq__", &Matrix::operator==);
    
    m.def("addMatrix", &addMatrix, "A function that adds 2 matrices of the same size");
    m.def("naiveMatMul", &naiveMatMul, "A function that multiplies 2 matrices of sizes (n, m), (m, o)");
    m.def("multiplyMatrix", &multiplyMatrix, "A function that multiplies 2 matrices of sizes (n, m), (m, o)");
    m.def("columnMajorMatMul", &columnMajorMatMul, "A function that multiplies 2 matrices of sizes (n, m), (m, o) column major");

}

