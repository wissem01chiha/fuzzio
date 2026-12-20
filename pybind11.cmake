# Copyright 2025-2026, Wissem Chiha.
#
# SPDX-License-Identifier: MIT
#
# Distributed under the MIT Software License.
#
# Original Author:
# 2025 Wissem Chiha <chihawissem08@gmail.com>

cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

if(NOT DEFINED PYBIND11_VERSION)
    message(FATAL_ERROR "Pybind11 version must be specified with the PYBIND11_VERSION variable.")
endif()

find_package(pybind11 QUIET)

if(pybind11_FOUND)
    message(STATUS "Pybind Found : ${pybind11_INCLUDE_DIRS}")
else()
    include(FetchContent)
    set(FETCHCONTENT_QUIET FALSE)
    FetchContent_Declare(
    pybind11
    URL https://github.com/pybind/pybind11/archive/v${PYBIND11_VERSION}.tar.gz
    )
    FetchContent_GetProperties(pybind11)
    if(NOT pybind11_POPULATED)
        FetchContent_Populate(pybind11)
        add_subdirectory(${pybind11_SOURCE_DIR} ${pybind11_BINARY_DIR})
    endif()
endif()