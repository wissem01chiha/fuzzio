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

#ifndef UTF8STRINGGENERATOR_HPP
#define UTF8STRINGGENERATOR_HPP

#include "LLVMFuzzGenerator.hpp"
#include "LLVMFuzzInput.hpp"

namespace LLVMFuzz
{

    /// A String based generator that genarte std::string based data objects
    /// from raw fuzzing inputs
    class UTF8StringGenerator final : public LLVMFuzzGenerator<std::string>
    {
      public:
        explicit UTF8StringGenerator(size_t maxLength = 256)
            : m_maxLength(maxLength)
        {
        }

        std::string generate(LLVMFuzzInput &input) const override
        {
            size_t limit = std::min(m_maxLength, input.remain());
            if (limit == 0)
            {
                return {};
            }
            size_t length = input.consume<uint8_t>() % (limit + 1);
            return input.consumeBytes(length);
        };

      private:
        size_t m_maxLength;
    };

}; // namespace LLVMFuzz

#endif // UTF8STRINGGENERATOR_HPP
