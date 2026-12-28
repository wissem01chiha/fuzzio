/*
 * Copyright 2026-2027 Wissem Chiha
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "LLVMFuzzGenerator.hpp"
#include "LLVMFuzzInput.hpp"

namespace LLVMFuzz
{
    /// https://github.com/llvm/llvm-project/blob/4ec8b5663ddbac3a79ee03cc25279f80d8a20a33/compiler-rt/include/fuzzer/FuzzedDataProvider.h#L56
    /// inspired generator, it generate a randommly string with a random length
    /// givne an intial seed
    class RandomLengthStringGenerator final
        : public LLVMFuzzGenerator<std::string>
    {
      public:
        using T = std::string;
        explicit RandomLengthStringGenerator(int seed) : m_seed(seed) {}
        T generate(LLVMFuzzInput &input) const override {}

      private:
        int m_seed;
    };

}; // namespace LLVMFuzz