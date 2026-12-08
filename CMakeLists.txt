# Copyright 2025 Dima Dmitriev.
# Distributed under the Boost Software License, Version 1.0. (See
# accompanying file LICENSE_1_0.txt or copy at
# http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.25)

project(option VERSION 2.0.0 LANGUAGES CXX)

option(option_BUILD_TEST "Adds 'option-test' target" ${PROJECT_IS_TOP_LEVEL})
option(option_CODEGEN_TEST "" ${PROJECT_IS_TOP_LEVEL})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(option INTERFACE
    "include/opt/option.hpp"
    "include/opt/option_fwd.hpp"

    "include/opt/details/preprocessor.hpp"
    include/opt/details/tysan.hpp
)
target_include_directories(option INTERFACE
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:include>"
)
target_compile_features(option INTERFACE cxx_std_20)

if (option_BUILD_TEST)
    add_subdirectory(test)
endif()
if (option_CODEGEN_TEST)
    add_subdirectory(test/codegen-test)
endif()
