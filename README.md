[![pre-commit.ci status](https://results.pre-commit.ci/badge/github/wissem01chiha/nihfuzz/master.svg)](https://results.pre-commit.ci/latest/github/wissem01chiha/nihfuzz/master)

# nihfuzz

nihfuzz is a small, lightweight, header-only C++17 library with utility scripts that speed up fuzzing harness generation for C++ projects. It provides composable generators that reduce the manual effort of bridging Clang guided fuzzing engine [LibFuzzer](https://releases.llvm.org/3.8.1/docs/LibFuzzer.html) input to custom user API functions.

nihfuzz defines and uses some generators which transofrom libFuzzer standard input data into a C++ compatible containers
and data types same as what [LLVM-FuzzedDataProvider](https://github.com/llvm/llvm-project/blob/main/compiler-rt/include/fuzzer/FuzzedDataProvider.h) but with more advanced providers and macros, this build-in generators are designed to be easily composable in order to build more complex generators for custom data structures and classes.


- How to write a 



it uses a small description file format for the targte api function, the input to fuzz, and genarte asmall wrapper harness for [libFuzzer](https://releases.llvm.org/3.8.1/docs/LibFuzzer.html) (the one currently supported) and related buidl files to make it easier to maintain fuzzing inputs

nihfuzz is maintly writing in lua and uses a simple .fuzztest file format to describe the targte fuzzer, which is  
are [toml](https://toml.io/en/) based file 




Usful Refrences :
- [FuzzGen - USENIX Security 2020]()
