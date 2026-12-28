![GitHub License](https://img.shields.io/github/license/wissem01chiha/fuzzio)
[![pre-commit.ci status](https://results.pre-commit.ci/badge/github/wissem01chiha/fuzzio/master.svg)](https://results.pre-commit.ci/latest/github/wissem01chiha/fuzzio/master)
[![CI Test Pipeline](https://github.com/wissem01chiha/fuzzio/actions/workflows/test.yml/badge.svg)](https://github.com/wissem01chiha/fuzzio/actions/workflows/test.yml)
[![CodeFactor](https://www.codefactor.io/repository/github/wissem01chiha/fuzzio/badge)](https://www.codefactor.io/repository/github/wissem01chiha/fuzzio)
[![Codacy Badge](https://app.codacy.com/project/badge/Grade/a95a891c9b2846029c93ac9431429224)](https://app.codacy.com/gh/wissem01chiha/fuzzio/dashboard?utm_source=gh&utm_medium=referral&utm_content=&utm_campaign=Badge_grade)

<!-- omit in toc -->
# fuzzio

- [Why ?](#why-)
- [How to write a harness ?](#how-to-write-a-harness-)
- [Installation](#installation)
- [I need help!](#i-need-help)

fuzzio is a small, lightweight, header-only c++17 library with utility scripts that speed up fuzzing harness generation for C++ projects. It provides composable generators that reduce the manual effort of bridging [clang](https://clang.llvm.org/) guided fuzzing engine [LibFuzzer](https://releases.llvm.org/3.8.1/docs/LibFuzzer.html) input to custom user API functions.

fuzzio defines and uses some generators which transofrom libFuzzer standard input data into a C++ compatible containers
and data types same as what [FuzzedDataProvider](https://github.com/llvm/llvm-project/blob/main/compiler-rt/include/fuzzer/FuzzedDataProvider.h) but with more advanced providers and macros, this build-in generators are designed to be easily composable in order to build more complex generators for custom data structures and classes.

Fuzzio sits between the raw bytes and the target function under test.
fuzzio is an early-stage C++ utility library, so it may be a while before it is ready for use, as I am not working on it on a regular basis. If you find any issues or have a feature request, please feel free to open an issue.

### Why ?
 
### How to write a harness ?

```cpp
LLVMFuzzTrace trace;

LLVMFuzzInput input(data, size);
input.setTrace(&trace);

auto value = generator.generate(input);

trace.print(std::cout);
```

### Installation

### I need help!

If you have a question or encounter a bug, please file an [issue on Github](https://github.com/wissem01chiha/fuzzio/issues)