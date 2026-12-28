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

#ifndef ARRAYBASEDGENERATOR_HPP
#define ARRAYBASEDGENERATOR_HPP

#include "LLVMFuzzGenerator.hpp"
#include "LLVMFuzzInput.hpp"

namespace LLVMFuzz
{
    /// Generator for fixed size array from std::array
    /// example hwo we generte an std::array<int, 5> from fuzzer input
    /// 
    /// ArrayBasedGenerator<IntegralGenerator<int>, 5> gen{IntegralGenerator<int>{}};
    /// LLVMFuzzInput input(data, size);
    /// std::array<int, 5> values = gen.generate(input);
    /// 
    template <typename ElementGenerator, std::size_t N>
    class ArrayBasedGenerator : public LLVMFuzzGenerator<ElementGenerator>
    {
      public:
        using T = typename ElementGenerator::ValueType;
        using ValueType = std::array<T, N>;

        explicit ArrayBasedGenerator(ElementGenerator elementGen)
            : m_elementGen(elementGen)
        {
        }

        ValueType generate(LLVMFuzzInput &input) const
        {
            ValueType result{};
            for (std::size_t i = 0; i < N; ++i)
            {
                result[i] = m_elementGen.generate(input);
            }
            return result;
        }

      private:
        ElementGenerator m_elementGen;
    };

}; // namespace LLVMFuzz

#endif // ARRAYBASEDGENERATOR_HPP