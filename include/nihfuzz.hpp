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

#ifndef NIHFUZZ_HPP
#define NIHFUZZ_HPP

/// Version Macros
#define NIHFUZZ_VERSION_MAJOR 0
#define NIHFUZZ_VERSION_MINOR 1
#define NIHFUZZ_VERSION_PATCH 0

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <variant>
#include <vector>

/// define extern export maros
#define FUZZ_API

namespace fuzz
{
    /// A small lighewigh LLVMFuzzInput wrapper over C style LibFuzzer standrad
    /// input
    class FUZZ_API LLVMFuzzInput final
    {
      public:
        LLVMFuzzInput(const uint8_t *data, size_t size)
            : m_data(data), m_size(size)
        {
        }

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

    // base inetrface for all compoable gnertors
    template <typename T>
    class FUZZ_API FuzzGen
    {
      public:
        using ValueType = T;
        virtual T generate(LLVMFuzzInput &input) const = 0;
        virtual ~FuzzGen() = default;
    };



   

    /// A String based generator that genarte std::string based data objects
    /// from raw fuzzing inputs
    class FUZZ_API StringGen final : public FuzzGen<std::string>
    {
      public:
        using ValueType = std::string;

        explicit StringGen(size_t maxLength = 256) : m_maxLength(maxLength) {}

        ValueType generate(LLVMFuzzInput &input) const override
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

    /// A base class for floating point numerical vlaues
    template <typename T>
    class FUZZ_API FloatingGen : public FuzzGen<T>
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
    class FUZZ_API FloatGen final : public FloatingGen<float>
    {
    };
    class FUZZ_API DoubleGen final : public FloatingGen<double>
    {
    };

    class FUZZ_API BoolGen final : public FuzzGen<bool>
    {
      public:
        bool generate(LLVMFuzzInput &input) const override
        {
            return (input.consume<uint8_t>() & 1) != 0;
        }
    };

    /// Generator for std::set<T>
    ///
    /// Example:
    ///   SetGen<IntegralGen<int>> gen(IntegralGen<int>{}, 20);
    ///
    ///   LLVMFuzzInput input(data, size);
    ///   std::set<int> values = gen.generate(input);
    template <typename ElemGen>
    class FUZZ_API SetGen final
        : public FuzzGen<std::set<typename ElemGen::ValueType>>
    {
      public:
        using T = typename ElemGen::ValueType;
        using ValueType = std::set<T>;

        explicit SetGen(ElemGen elementGen, size_t maxElements = 100)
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
        ElemGen m_elementGen;
        size_t m_maxElements;
    };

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
    class FUZZ_API MapGen final
        : public FuzzGen<std::map<typename KeyGen::ValueType,
                                  typename MappedGen::ValueType, Compare>>
    {
      public:
        using Key = typename KeyGen::ValueType;
        using Mapped = typename MappedGen::ValueType;
        using ValueType = std::map<Key, Mapped, Compare>;

        explicit MapGen(KeyGen keyGen, MappedGen mappedGen,
                        size_t maxElements = 100, Compare compare = Compare{})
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
    class FUZZ_API UnorderedMapGen final
        : public FuzzGen<
              std::unordered_map<typename KeyGen::ValueType,
                                 typename MappedGen::ValueType, Compare>>
    {
      public:
      private:
    };

    template <typename ElemGen>
    class FUZZ_API OptionalGen : public FuzzGen<std::optional<ElemGen>>
    {
      public:
      private:
    };

    /// RangeGen is a build-in
    template <typename T>
    class FUZZ_API RangeGen final : public FuzzGen<T>
    {
        static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>);
        using U = std::make_unsigned_t<T>;

      public:
        RangeGen(T min, T max) : m_min(min), m_max(max) { assert(min <= max); }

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


    /// VariantGen A std::variant of several generators
    template <typename T, typename... Gens>
    class FUZZ_API VariantGen final : public FuzzGen<T>
    {
      public:
      private:
        std::variant<Gens...> m_generators;
    };



    namespace math
    {
        // Returns a floating point number in the range [0.0, 1.0]. If there's
        // no input data left, always returns 0.
        template <typename T>
        class FUZZ_API ProbabilityGen final : public FuzzGen<T>
        {
            static_assert(std::is_floating_point_v<T>);

          public:
            using ValueType = T;
            ProbabilityGen() {}
            ValueType generate(LLVMFuzzInput &input) const override {}

          private:
        };

        /// Returns a floating point numeric (either double or float) without
        /// NAN or infinity similar to FloatingGen generator
        template <typename T>
        class FUZZ_API FiniteFloatingGen final : public FuzzGen<T>
        {
            static_assert(std::is_floating_point_v<T>);

          public:
            using ValueType = T;
            explicit FiniteFloatingGen() {}
            ValueType generate(LLVMFuzzInput &input) const override {}

          private:
        };

        /// Returns a sample from 0, ±1, min, max, powers of two ±1, usful in
        /// overflow detection and off-by-one bugs
        template <typename T>
        class FUZZ_API BoundaryIntGen final : public FuzzGen<T>
        {
          public:
            using ValueType = T;
            explicit BoundaryIntGen() {}
            ValueType generate(LLVMFuzzInput &input) const override {}

          private:
        };

        /// Returns a strictly poistive integer usful for functions that consume
        /// size lengths like 0, 1, capacity−1, capacity, capacity+1, to detect
        /// buffer overflows
        class FUZZ_API SizeGen final : public FuzzGen<size_t>
        {
          public:
            using ValueType = size_t;
            explicit SizeGen() {}
            ValueType generate(LLVMFuzzInput &input) const override {}

          private:
        };

    }; // namespace math

    /// Other extra generators

    /// This is a string generator to generate valid palindrome strings
    /// for tetsing functions with such kind of strings, we use the raw bytes
    /// from the input fuzzer and we mirror them, so the string length is always
    /// 2 * input length, passing a max length of maxLength we will only consume
    /// maxLength/2 from the fuzzer bytes, note that this generator works on bytes
    /// so multi-byte UTF-8 characters would be broken when reversed
    class FUZZ_API PalindromeStringGen final : public FuzzGen<std::string>
    {
      public:
        using ValueType = std::string;
        explicit PalindromeStringGen(size_t maxLength = 256)
            : m_maxLength(maxLength)
        {
        }
        ValueType generate(LLVMFuzzInput &input) const override {}

      private:
        size_t m_maxLength;
    };

    /// A Json based generator that transfom arbitry byte of data
    /// into a complinet json strings
    class FUZZ_API JsonGen final
    {
      public:
        JsonGen() {}

      private:
    };


    ///
    class FUZZ_API CSVGen final
    {
      public:
        CSVGen() {}

      private:
    };

}; // namespace fuzz

#endif // NIHFUZZ_HPP
