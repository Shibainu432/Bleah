enable_testing()

add_executable(test_spinor test_cpp_solver.cpp)
target_link_libraries(test_spinor bleah_core)
target_include_directories(test_spinor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src/cpp/include)

add_test(NAME SpinorTest COMMAND test_spinor)
