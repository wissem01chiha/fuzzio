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
#include <map>
#include <unordered_map>

namespace LLVMFuzz
{
    /// Generator for std::map<key, value>
    /// Example:
    ///   MapGen<IntegralGen<int>, StringGen> gen(
    ///   IntegralGen<int>{},
    ///   StringGen(128),
    ///   20
    ///   );
    ///   LLVMFuzzInput input(data, size);
    ///   std::map<int, std::string> values = gen.generate(input);
    template <typename KeyGen, typename MappedGen,
              typename Compare = std::less<typename KeyGen::ValueType>>
    class MapBasedGenerator final
        : public LLVMFuzzGenerator<
              std::map<typename KeyGen::ValueType,
                       typename MappedGen::ValueType, Compare>>
    {
      public:
        using Key = typename KeyGen::ValueType;
        using Mapped = typename MappedGen::ValueType;
        using ValueType = std::map<Key, Mapped, Compare>;

        explicit MapBasedGenerator(KeyGen keyGen, MappedGen mappedGen,
                                   size_t maxElements = 100,
                                   Compare compare = Compare{})
            : m_keyGen(std::move(keyGen)), m_mappedGen(std::move(mappedGen)),
              m_maxElements(maxElements), m_compare(std::move(compare))
        {
        }

        ValueType generate(LLVMFuzzInput &input) const override
        {
            const size_t limit = std::min(m_maxElements, size_t{255});
            const size_t count = input.consume<uint8_t>() % (limit + 1);
            ValueType result(m_compare);
            for (size_t i = 0; i < count; ++i)
            {
                Key key = m_keyGen.generate(input);
                Mapped value = m_mappedGen.generate(input);
                result.insert_or_assign(std::move(key), std::move(value));
            }
            return result;
        }

      private:
        KeyGen m_keyGen;
        MappedGen m_mappedGen;
        size_t m_maxElements;
        Compare m_compare;
    };

    /// same as previous but for unoredred_map generation
    template <typename KeyGen, typename MappedGen,
              typename Compare = std::less<typename KeyGen::ValueType>>
    class UnorderedMapGenerator final
        : public LLVMFuzzGenerator<
              std::unordered_map<typename KeyGen::ValueType,
                                 typename MappedGen::ValueType, Compare>>
    {
      public:
      private:
    };

}; // namespace LLVMFuzz