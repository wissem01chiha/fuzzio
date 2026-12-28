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

#ifndef SIZEBASEDGENERATOR_HPP
#define SIZEBASEDGENERATOR_HPP

#include "LLVMFuzzGenerator.hpp"
#include "LLVMFuzzInput.hpp"

namespace LLVMFuzz
{

    /// Returns a strictly poistive integer usful for functions that consume
    /// size lengths like 0, 1, capacity−1, capacity, capacity+1, to detect
    /// buffer overflows
    class SizeBasedGenerator final : public LLVMFuzzGenerator<size_t>
    {
      public:
        using ValueType = size_t;
        explicit SizeBasedGenerator() {}
        ValueType generate(LLVMFuzzInput &input) const override {}

      private:
    };

}; // namespace LLVMFuzz

#endif // SIZEBASEDGENERATOR_HPP