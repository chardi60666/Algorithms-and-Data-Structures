cmake_minimum_required(VERSION 3.14)
project(DataStructure LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Algorithms STATIC
    lib_easy_example/easy_example.cpp
    lib_easy_example/easy_example.h
    lib_structures/brackets.cpp
    lib_structures/brackets.h
)
target_include_directories(Algorithms PUBLIC lib_easy_example ${CMAKE_CURRENT_SOURCE_DIR})

add_library(List STATIC lib_list/list.cpp lib_list/list.h)
target_include_directories(List PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(MultiStack STATIC lib_multistack/multistack.cpp
    lib_multistack/multistack.h)
target_include_directories(MultiStack PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(DLinkedList STATIC lib_dlinkedlist/dlinkedlist.cpp
    lib_dlinkedlist/dlinkedlist.h)
target_include_directories(DLinkedList PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(Stack STATIC lib_structures/stack.cpp lib_structures/stack.h)
target_link_libraries(Stack PUBLIC List)
add_library(Queue STATIC lib_structures/queue.cpp lib_structures/queue.h)
target_link_libraries(Queue PUBLIC List)
target_link_libraries(Algorithms PUBLIC Stack Queue)

add_library(Expression STATIC
    lib_expression/lexem.h
    lib_expression/parser.h
    lib_expression/parser.cpp
    lib_expression/math_functions.h
    lib_expression/math_functions.cpp
    lib_expression/expression.h
    lib_expression/expression.cpp
)
target_link_libraries(Expression PUBLIC List Stack)

add_executable(Calculator main/calculator.cpp)
target_link_libraries(Calculator PRIVATE Expression)
set_target_properties(Calculator PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/main"
)

add_executable(DS_APP main/main.cpp)
target_link_libraries(DS_APP PRIVATE Algorithms List MultiStack DLinkedList)
set_target_properties(DS_APP PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/main"
)

option(BTEST "Build tests" ON)
if(BTEST)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF)
    set(INSTALL_GTEST OFF)
    add_subdirectory(third_party/gtest EXCLUDE_FROM_ALL)
    enable_testing()

    add_executable(DS_TESTS
        tests/test_easy_example.cpp
        tests/test_structures.cpp
        tests/test_list.cpp
        tests/test_multistack.cpp
        tests/test_dlinkedlist.cpp
        tests/test_calculator.cpp
    )
    target_link_libraries(DS_TESTS PRIVATE
        Algorithms List MultiStack DLinkedList Expression gtest_main
    )
    set_target_properties(DS_TESTS PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/tests"
    )
    add_test(NAME DS_TESTS COMMAND DS_TESTS)
endif()
