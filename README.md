[![pre-commit.ci status](https://results.pre-commit.ci/badge/github/wissem01chiha/nihfuzz/master.svg)](https://results.pre-commit.ci/latest/github/wissem01chiha/nihfuzz/master)
[![Nihfuzz Test Pipeline](https://github.com/wissem01chiha/nihfuzz/actions/workflows/test.yml/badge.svg)](https://github.com/wissem01chiha/nihfuzz/actions/workflows/test.yml)

# nihfuzz

nihfuzz is a small, lightweight, header-only C++17 library with utility scripts that speed up fuzzing harness generation for C++ projects. It provides composable generators that reduce the manual effort of bridging Clang guided fuzzing engine [LibFuzzer](https://releases.llvm.org/3.8.1/docs/LibFuzzer.html) input to custom user API functions.

nihfuzz defines and uses some generators which transofrom libFuzzer standard input data into a C++ compatible containers
and data types same as what [FuzzedDataProvider](https://github.com/llvm/llvm-project/blob/main/compiler-rt/include/fuzzer/FuzzedDataProvider.h) but with more advanced providers and macros, this build-in generators are designed to be easily composable in order to build more complex generators for custom data structures and classes.

nihfuzz is an early-stage C++ utility library, so it may be a while before it is ready for use, as I am not working on it on a regular basis. If you find any issues or have a feature request, please feel free to open an issue.