# Copyright 2026-2027 Wissem Chiha
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#    http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

cmake_minimum_required(VERSION 3.31.6 FATAL_ERROR)

project(
  fuzzio
  VERSION 0.1.0
  DESCRIPTION ""
  HOMEPAGE_URL "https://github.com/wissem01chiha/fuzzio"
  LANGUAGES C CXX
)

include(CMakePackageConfigHelpers)
include(CTest)
include(GNUInstallDirs)

# Generate 'compile_commands.json' for clang_complete
set(CMAKE_EXPORT_COMPILE_COMMANDS OFF)

# fuzzio require  C++ 17 support, at a minimum. The `CMAKE_CXX_STANDARD` variable
# is referenced when a target is created to initialize the CXX_STANDARD target
# property.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#
set(CMAKE_CXX_EXTENSIONS OFF)

cmake_dependent_option(fuzzio.tests
  "Build the fuzzio tests and integrate with ctest"
   ON "BUILD_TESTING" OFF)

cmake_dependent_option(fuzzio.benchmark
  "Build the mio benchmarking suite"
  ON "BUILD_TESTING" OFF)

cmake_dependent_option(fuzzio.installation
  "Include fuzzio in the install set"
  "${INSTALL_SUBPROJECTS}" ON)

# fuzzio has no compiled components. As such, we declare it as an `INTERFACE`
# library,
add_library(fuzzio INTERFACE)
add_library(fuzzio::fuzzio ALIAS fuzzio)

string(CONCAT prefix
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")

target_sources(fuzzio INTERFACE
  "${prefix}/fuzzio.hpp"
  "${prefix}/fuzzio/ArrayGenerator.hpp"
  "${prefix}/fuzzio/Base64StringGenerator.hpp"
  "${prefix}/fuzzio/BooleanGenerator.hpp"
  "${prefix}/fuzzio/LLVMFuzzGenerator.hpp"
  "${prefix}/fuzzio/LLVMFuzzInput.hpp"
  "${prefix}/fuzzio/VectorGenerator.hpp"
  "${prefix}/fuzzio/PalindromeStringGenerator.hpp"
  "${prefix}/fuzzio/UTF8StringGenerator.hpp")
