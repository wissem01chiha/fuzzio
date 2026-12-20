# Copyright 2026, Wissem Chiha.
#
# SPDX-License-Identifier: MIT
#
# Distributed under the MIT Software License.
# (See accompanying file LICENSE.txt or copy at
# http://www.boost.org/LICENSEtxt)
#
# Original Author:
# 2026 Wissem Chiha <chihawissem08@gmail.com>

# Install/Configure LLVM 
#
#  Required Varibales:
#    LLVM_VERSION /or LLVM_SDK_VERSION
#  Optional Varibles 
#       LLVM_INSTALL_DIR
#       LLVM_ARCH
#       LLVM_URL_FILENAME Only if LLVM_VERSION is defined 
#
# if the  LLVM_TRUST_SYSTEM_VERSION is set to ON, the script will just use 
# find_package to locat LLVM installation on hLLVM_OS_NAMEt system and thrw a build failure if not found
# otherwise it will proceed to install the exact binaries of the requested LLVM_VERSION 
# 
# note due to the heavy aspect of building LLVM from scratch , this script do not
# support fteching and builidng the LLVM toolhcina from scrath, so it dowloaded and 
# installed the raw binaries, to mad ethem avliable for build system
# this script is often paired with a FindLLVM cmake module find a copy here
#
#  NOTE for LLVM_VERSION : 
#     proven to work starting from 20.1.0 version , older ones need patch
#
# Note this script is very expeoimrntal and subjetc to many updates get a copy at 
# https://github.com/wissem01chiha/symcc-rt/tree/main/cmake/LLVM.cmake
# https://releases.llvm.org/

if(DEFINED LLVM_VERSION AND DEFINED LLVM_SDK_VERSION)
    message(FATAL_ERROR "Only one LLVM_VERSION or LLVM_SDK_VERSION should be defined")
endif()

if(DEFINED LLVM_VERSION)
  set(LLVM_MAX_SUPPORTED_VERSION "23.1.8")
  set(LLVM_MIN_SUPPORTED_VERSION "7.0.1")
endif()

if(DEFINED LLVM_SDK_VERSION)
  set(LLVM_SDK_MAX_SUPPORTED_VERSION "22.1.8")
  set(LLVM_SDK_MIN_SUPPORTED_VERSION "9.0.1")
endif()

if(DEFINED LLVM_SDK_VERSION)
  if(LLVM_SDK_VERSION VERSION_GREATER LLVM_SDK_MAX_SUPPORTED_VERSION OR
      LLVM_SDK_VERSION VERSION_LESS LLVM_SDK_MIN_SUPPORTED_VERSION)
    message(FATAL_ERROR "LLVM ${LLVM_SDK_VERSION} is outside the supported range "
            "${LLVM_SDK_MIN_SUPPORTED_VERSION} to ${LLVM_SDK_MAX_SUPPORTED_VERSION}")
  endif()
endif()

if(DEFINED LLVM_VERSION)
  if(LLVM_VERSION VERSION_GREATER LLVM_MAX_SUPPORTED_VERSION OR
      LLVM_VERSION VERSION_LESS LLVM_MIN_SUPPORTED_VERSION)
    message(FATAL_ERROR "LLVM ${LLVM_VERSION} is outside the supported range "
            "${LLVM_MIN_SUPPORTED_VERSION} to ${LLVM_MAX_SUPPORTED_VERSION}")
  endif()
endif()

if(DEFINED LLVM_SDK_VERSION)
  find_package(LLVM ${LLVM_SDK_VERSION} QUIET CONFIG)
  if(LLVM_FOUND)
    message(STATUS "LLVM SDK ${LLVM_SDK_VERSION} Found : ${LLVM_LIBRARY_DIRS}")
    return()
  endif()
endif()

if(DEFINED LLVM_VERSION)
  find_package(LLVM ${LLVM_VERSION} QUIET CONFIG)
  if(LLVM_FOUND)
    message(STATUS "LLVM ${LLVM_VERSION} Found : ${LLVM_LIBRARY_DIRS}")
    return()
  endif()
endif()

if(NOT DEFINED LLVM_INSTALL_DIR)
  set(LLVM_INSTALL_DIR "${CMAKE_BINARY_DIR}/install/llvm")
endif()

if(NOT DEFINED LLVM_ARCH)
  if(CMAKE_SYSTEM_PROCESSOR MATCHES "AMD64|x86_64")
    set(LLVM_ARCH "x86_64")
    if(WIN32)
      set(LLVM_ARCH "x64")
    endif()
  elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|aarch64|arm64")
    set(LLVM_ARCH "arm64")
  else()
    message(FATAL_ERROR "unsupported processor ${CMAKE_SYSTEM_PROCESSOR}")
  endif()
endif()

if(DEFINED LLVM_SDK_VERSION)
  if(WIN32)
    set(LLVM_OS_NAME windows)
    set(LLVM_PACKAGE_EXTENSION 7z)
  elseif(APPLE)
    set(LLVM_OS_NAME macosx)
    set(LLVM_PACKAGE_EXTENSION tar.zst)
  else()
    set(LLVM_OS_NAME linux)
    set(LLVM_PACKAGE_EXTENSION tar.zst)
  endif()

  set(LLVM_SDK_URL_NAME "llvm-${LLVM_SDK_VERSION}-${LLVM_OS_NAME}-${LLVM_ARCH}-withAsserts.${LLVM_PACKAGE_EXTENSION}")
  set(LLVM_SDK_URL  "https://github.com/ldc-developers/llvm-project/releases/download/ldc-v${LLVM_SDK_VERSION}/${LLVM_SDK_URL_NAME}")
  set(LLVM_DOWNLOAD_DIR "${CMAKE_BINARY_DIR}/_deps/llvm-${LLVM_SDK_VERSION}")

  set(LLVM_ARCHIVE "${CMAKE_BINARY_DIR}/${LLVM_SDK_URL_NAME}")
  if(EXISTS "${LLVM_ARCHIVE}")
    message(STATUS "LLVM SDK archive already downloaded: ${LLVM_ARCHIVE}")
  else()
    file(DOWNLOAD "${LLVM_SDK_URL}" "${LLVM_ARCHIVE}" TIMEOUT 1800 SHOW_PROGRESS STATUS status)
    list(GET status 0 code)
    if(NOT code EQUAL 0)
      file(REMOVE "${CMAKE_BINARY_DIR}/${LLVM_SDK_URL_NAME}")
      message(FATAL_ERROR "Download failed: ${LLVM_SDK_URL}\n${status}")
    endif()
  endif()

  file(GLOB llvm_content LIST_DIRECTORIES TRUE "${LLVM_DOWNLOAD_DIR}/*")
  if(llvm_content)
    message(STATUS "${LLVM_DOWNLOAD_DIR} is not empty")
  else()
    file(ARCHIVE_EXTRACT INPUT "${LLVM_ARCHIVE}" DESTINATION "${LLVM_DOWNLOAD_DIR}")
  endif()

endif()

if(DEFINED LLVM_VERSION)
  # LLVM tarball file name, this proven to work for newer
  # release only for older ones override with -DLLVM_URL_FILENAME 
  # configuration variable proven for >= 19.1.7
  if(NOT DEFINED LLVM_URL_FILENAME ) # AND LLVM_VERSION VERSION_GREATER_EQUAL "19.1.0"

    if(LLVM_ARCH MATCHES "x64|x86_64|AMD64")
      set(_arch x86_64)
    elseif(LLVM_ARCH MATCHES "arm64|aarch64|ARM64")
      set(_arch arm64)
    else()
      message(FATAL_ERROR "unsupported LLVM_ARCH '${LLVM_ARCH}'")
    endif()
    
    if(WIN32)
      if(_arch STREQUAL "x86_64")
        set(_win_arch x86_64)
      else()
        set(_win_arch aarch64)
      endif()
      set(LLVM_URL_FILENAME "clang+llvm-${LLVM_VERSION}-${_win_arch}-pc-windows-msvc.tar.xz")
    elseif(APPLE)
      if(NOT _arch STREQUAL "arm64")
        message(FATAL_ERROR "No official x86_64 macOS binaries; use Apple Silicon or Homebrew")
      endif()
      set(LLVM_URL_FILENAME "LLVM-${LLVM_VERSION}-macOS-ARM64.tar.xz")
    elseif(_arch STREQUAL "x86_64")
      set(LLVM_URL_FILENAME "LLVM-${LLVM_VERSION}-Linux-X64.tar.xz")
    else()
      set(LLVM_URL_FILENAME "LLVM-${LLVM_VERSION}-Linux-ARM64.tar.xz")
    endif()
  endif()

  # from this setp and beyond things will be very hardcoded and messy, sorry 
  if(NOT DEFINED LLVM_URL_FILENAME AND LLVM_VERSION VERSION_LESS "20.1.0")


  endif()

  set(LLVM_URL "https://github.com/llvm/llvm-project/releases/download/llvmorg-${LLVM_VERSION}/${LLVM_URL_FILENAME}")
  set(LLVM_DOWNLOAD_DIR "${CMAKE_BINARY_DIR}/_deps/llvm-${LLVM_VERSION}")
  set(LLVM_ARCHIVE "${CMAKE_BINARY_DIR}/${LLVM_URL_FILENAME}")

  if(EXISTS "${LLVM_ARCHIVE}")
    message(STATUS "LLVM archive already downloaded: ${LLVM_ARCHIVE}")
  else()
    file(DOWNLOAD "${LLVM_URL}" "${LLVM_ARCHIVE}" TIMEOUT 1800 SHOW_PROGRESS STATUS status)
    list(GET status 0 code)
    if(NOT code EQUAL 0)
      file(REMOVE "${CMAKE_BINARY_DIR}/${LLVM_URL}")
      message(FATAL_ERROR "Download failed: ${LLVM_URL_FILENAME}\n${status}")
    endif()
  endif()

  file(GLOB llvm_content LIST_DIRECTORIES TRUE "${LLVM_DOWNLOAD_DIR}/*")
  if(llvm_content)
    message(STATUS "${LLVM_DOWNLOAD_DIR} is not empty")
  else()
    file(ARCHIVE_EXTRACT INPUT "${LLVM_ARCHIVE}" DESTINATION "${LLVM_DOWNLOAD_DIR}")
  endif()

endif()

find_package(LLVM REQUIRED CONFIG)