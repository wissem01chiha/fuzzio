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

    /// Generator for std::set<T>
    ///
    /// Example:
    ///   SetBasedGenerator<IntegralGen<int>> gen(IntegralGen<int>{}, 20);
    ///
    ///   LLVMFuzzInput input(data, size);
    ///   std::set<int> values = gen.generate(input);
    template <typename ElementGenerator>
    class SetBasedGenerator final
        : public LLVMFuzzGenerator<
              std::set<typename ElementGenerator::ValueType>>
    {
      public:
        using T = typename ElementGenerator::ValueType;
        using ValueType = std::set<T>;

        explicit SetBasedGenerator(ElementGenerator elementGen,
                                   size_t maxElements = 100)
            : m_elementGen(std::move(elementGen)), m_maxElements(maxElements)
        {
        }

        ValueType generate(LLVMFuzzInput &input) const override
        {
            const size_t limit = std::min(m_maxElements, size_t{255});
            const size_t count = input.consume<uint8_t>() % (limit + 1);
            ValueType result;
            for (size_t i = 0; i < count; ++i)
            {
                result.insert(m_elementGen.generate(input));
            }
            return result;
        }

      private:
        ElementGenerator m_elementGen;
        size_t m_maxElements;
    };

}; // namespace LLVMFuzz