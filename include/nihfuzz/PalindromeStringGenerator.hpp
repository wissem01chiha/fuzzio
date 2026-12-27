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

#ifndef STRING_HPP
#define STRING_HPP

#include "LLVMFuzzGenerator.hpp"
#include "LLVMFuzzInput.hpp"

namespace LLVMFuzz
{

    /// This is a string generator to generate valid palindrome strings
    /// for tetsing functions with such kind of strings, we use the raw bytes
    /// from the input fuzzer and we mirror them, so the string length is always
    /// 2 * input length, passing a max length of maxLength we will only consume
    /// maxLength/2 from the fuzzer bytes, note that this generator works on
    /// bytes so multi-byte UTF-8 characters would be broken when reversed
    class PalindromeStringGenerator final
        : public LLVMFuzzGenerator<std::string>
    {
      public:
        using ValueType = std::string;
        explicit PalindromeStringGenerator(size_t maxLength = 256)
            : m_maxLength(maxLength)
        {
        }
        ValueType generate(LLVMFuzzInput &input) const override
        {
            return ValueType();
        }

      private:
        size_t m_maxLength;
    };

}; // namespace LLVMFuzz

#endif // STRING_HPP
