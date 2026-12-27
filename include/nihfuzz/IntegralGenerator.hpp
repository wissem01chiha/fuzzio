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

#ifndef INTEGRALGENERATOR_HPP
#define INTEGRALGENERATOR_HPP

#include "LLVMFuzzGenerator.hpp"
#include "LLVMFuzzInput.hpp"

namespace LLVMFuzz
{

    /// baisc gnertor for integtaela data types
    /// https://en.cppreference.com/cpp/language/types#Integral_types
    /// integral types are
    /// - Standard integer types
    /// - Boolean type
    /// - Character types ...
    /// example usage :
    /// LLVMFuzzInput input(data, size);
    /// IntegralGen<int> gen;
    /// int value = gen.generate(input);
    template <typename T>
    class IntegralGenerator final : public LLVMFuzzGenerator<T>
    {
        static_assert(std::is_integral_v<T>, "");

      public:
        T generate(LLVMFuzzInput &input) const override
        {
            return input.consume<T>();
        }
    };

}; // namespace LLVMFuzz

#endif // INTEGRALGENERATOR_HPP