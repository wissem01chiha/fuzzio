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

#ifndef LLVMFUZZINPUT_HPP
#define LLVMFUZZINPUT_HPP

#include <cstdint>
#include <string>
#include <math.h>
#include <type_traits>
#include <algorithm>

namespace LLVMFuzz 
{
    /// A small lighewigh LLVMFuzzInput wrapper over C style LibFuzzer standrad
    /// input
    class LLVMFuzzInput final
    {
      public:
        LLVMFuzzInput(const uint8_t *data, size_t size)
            : m_data(data), m_size(size)
        {
        }

        ///
        size_t remain() const { return m_size - m_offset; }

        /// we restrict the conume to integrla unisgned and no-bool types
        /// /because arbitrray raw bytes do not produce necarraly valid bool
        /// reperttaion and float one they can be NAN or infinte
        template <typename T>
        T consume()
        {
            static_assert(std::is_integral_v<T> && std::is_unsigned_v<T> &&
                              !std::is_same_v<T, bool>,
                          "");
            T value = 0;
            constexpr size_t width = sizeof(T);
            const size_t n = std::min(width, remain());

            for (size_t i = 0; i < n; ++i)
            {
                value |= static_cast<T>(m_data[m_offset++]) << (i * 8);
            }
            return value;
        }

        /// this is for StringGen that needs to consume multiple consecutive
        /// bytes.
        std::string consumeBytes(size_t count)
        {
            count = std::min(count, remain());
            std::string result;
            result.reserve(count);

            for (size_t i = 0; i < count; ++i)
            {
                result.push_back(static_cast<char>(m_data[m_offset++]));
            }
            return result;
        }

      private:
        const uint8_t *m_data;
        size_t m_size;
        size_t m_offset = 0;
    };

}; // namespace LLVMFuzz 

#endif // LLVMFUZZINPUT_HPP
