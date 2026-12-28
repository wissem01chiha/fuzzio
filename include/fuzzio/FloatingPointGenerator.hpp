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

#ifndef FLOATINGPOINTGENERATOR_HPP
#define FLOATINGPOINTGENERATOR_HPP

#include "LLVMFuzzGenerator.hpp"
#include "LLVMFuzzInput.hpp"

namespace LLVMFuzz
{

    /// A base class for floating point numerical vlaues
    /// explict instancation for float and double
    /// example to use LLVMFuzzInput input(data, size);
    ///
    //  FloatGen floatGen;
    /// DoubleGen doubleGen;
    ///
    /// float f = floatGen.generate(input);
    /// double d = doubleGen.generate(input);
    /// or if we want to use inside a vector
    /// VectorGen<FloatGen> floatVectorGen(FloatGen{}, 100);
    /// VectorGen<DoubleGen> doubleVectorGen(DoubleGen{}, 100);

    template <typename T>
    class FloatingPointGenerator : public LLVMFuzzGenerator<T>
    {
        static_assert(std::is_floating_point_v<T>);
        static_assert(std::is_same_v<T, float> || std::is_same_v<T, double>);

      public:
        using ValueType = T;
        ValueType generate(LLVMFuzzInput &input) const override
        {
            static_assert(std::numeric_limits<T>::is_iec559);
            using Bits = std::conditional_t<std::is_same_v<T, float>, uint32_t,
                                            uint64_t>;
            static_assert(sizeof(Bits) == sizeof(T));
            Bits bits = input.consume<Bits>();
            T value;
            std::memcpy(&value, &bits, sizeof(T));
            return value;
        }
    };

    class FloatGenerator final : public FloatingPointGenerator <float>
    {
    };
    class DoubleGenerator final : public FloatingPointGenerator<double>
    {
    };


        /// Returns a floating point numeric (either double or float) without
        /// NAN or infinity similar to FloatingGen generator
        template <typename T>
        class FiniteFloatingGen final : public LLVMFuzzGenerator<T>
        {
            static_assert(std::is_floating_point_v<T>);

          public:
            using ValueType = T;
            explicit FiniteFloatingGen() {}
            ValueType generate(LLVMFuzzInput &input) const override {}

          private:
        };

} // namespace LLVMFuzz

#endif // FLOATINGPOINTGENERATOR_HPP