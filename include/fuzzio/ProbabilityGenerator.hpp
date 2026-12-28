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

        // Returns a floating point number in the range [0.0, 1.0]. If there's
        // no input data left, always returns 0.
        template <typename T>
        class  ProbabilityGenerator final : public LLVMFuzzGenerator<T>
        {
            static_assert(std::is_floating_point_v<T>);

          public:
            using ValueType = T;
            ProbabilityGenerator() {}
            ValueType generate(LLVMFuzzInput &input) const override {}

          private:
        };

    }; // LLVMFuzz