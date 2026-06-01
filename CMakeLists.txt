cmake_minimum_required(VERSION 3.20)
project(Bleah VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Options
option(ENABLE_PYTHON_BINDINGS "Build Python bindings" ON)
option(ENABLE_JULIA_BINDINGS "Build Julia bindings" OFF)
option(ENABLE_WASM "Build WebAssembly module" OFF)
option(ENABLE_TESTS "Build tests" ON)
option(USE_MKL "Use Intel MKL instead of OpenBLAS" OFF)

# Find required packages
find_package(Eigen3 3.3 REQUIRED NO_MODULE)

if(USE_MKL)
    find_package(MKL REQUIRED)
    set(BLAS_LIBRARIES MKL::MKL)
else()
    find_package(BLAS REQUIRED)
    find_package(LAPACK REQUIRED)
endif()

# Main library
add_library(bleah_core SHARED
    src/cpp/src/lamet_solver.cpp
    src/cpp/src/dirac_equation.cpp
    src/cpp/src/bound_state.cpp
    src/cpp/src/spinor.cpp
    src/cpp/src/flavor_matrices.cpp
    src/cpp/src/wavefunction.cpp
)

target_include_directories(bleah_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/cpp/include
    ${EIGEN3_INCLUDE_DIR}
)

target_link_libraries(bleah_core
    Eigen3::Eigen
    ${BLAS_LIBRARIES}
    ${LAPACK_LIBRARIES}
)

# Python bindings
if(ENABLE_PYTHON_BINDINGS)
    find_package(Python3 COMPONENTS Interpreter Development REQUIRED)
    find_package(pybind11 CONFIG REQUIRED)
    
    pybind11_add_module(bleah_py src/cpp/src/python_bindings.cpp)
    target_link_libraries(bleah_py PRIVATE bleah_core)
    target_include_directories(bleah_py PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/cpp/include)
    
    install(TARGETS bleah_py DESTINATION .)
endif()

# Tests
if(ENABLE_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Installation
install(TARGETS bleah_core
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY src/cpp/include/ DESTINATION include/bleah)