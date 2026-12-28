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

    /// RangeGen is a build-in
    template <typename T>
    class RangeBasedGenerator final : public LLVMFuzzGenerator<T>
    {
        static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>);
        using U = std::make_unsigned_t<T>;

      public:
        RangeBasedGenerator(T min, T max) : m_min(min), m_max(max)
        {
            assert(min <= max);
        }

        T generate(LLVMFuzzInput &input) const override
        {
            const U span =
                static_cast<U>(static_cast<U>(m_max) - static_cast<U>(m_min));
            U raw = input.consume<U>();
            if (span != std::numeric_limits<U>::max())
                raw %= static_cast<U>(span + 1);
            return static_cast<T>(static_cast<U>(m_min) + raw);
        }

      private:
        T m_min;
        T m_max;
    };

}; // namespace LLVMFuzz