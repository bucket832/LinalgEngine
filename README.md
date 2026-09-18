# LinalgEngine
Simple linear algebra engine to understand ML efficiency. The goal of this project is to approach Numpy efficiency on 
common linear algebra algorithms. 


## Usage
pip install .
python3 python/workspace.py



# Project Structure
## bindings/
Pybind11 cpp code that links cpp functions to their python names


## include/
Cpp library header files

## src/
Cpp library source code
- The interesting code
- I am working with clang++



Latest update:
- I was working on addition, trying to show SIMD speedup, but can't prevent compiler from vectorizing.
    - Rather, can't tell if it is or not
