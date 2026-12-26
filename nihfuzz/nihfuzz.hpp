/**
     Copyright 2026-2027 Wissem Chiha

     Licensed under the Apache License, Version 2.0 (the "License");
     you may not use this file except in compliance with the License.
     You may obtain a copy of the License at

         http://www.apache.org/licenses/LICENSE-2.0

     Unless required by applicable law or agreed to in writing, software
     distributed under the License is distributed on an "AS IS" BASIS,
     WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
     See the License for the specific language governing permissions and
     limitations under the License.
 */

// defineing basic gnertor composble class
//
// VectorGen<T>(Gen<T>)
// OptionalGen<T>(Gen<T>)
// ArrayGen<T, N>(Gen<T>)
// PairGen<A, B>(Gen<A>, Gen<B>)
// StructGen<T>(...)

#pragma once

#define NIHFUZZ_VERSION_MAJOR 0
#define NIHFUZZ_VERSION_MINOR 1
#define NIHFUZZ_VERSION_PATCH 0

#include <cstdint>
#include <cstddef>
#include <utility>
#include <functional>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include <cstring>
#include <map>
#include <tuple>
#include <algorithm>
#include <type_traits>

// small lighewigh FuzzInout contex
class LLVMFuzzInput final {
public:
    LLVMFuzzInput(const uint8_t* data, size_t size) : m_data(data), m_size(size) {}

    size_t remain() const { return m_size - m_offset;}

    /// we restrict the conume to integrla unisgned and no-bool types
    /// /because arbitrray raw bytes do not produce necarraly valid bool reperttaion and float one
    /// they can be NAN or infinte
    template<typename T>
    T consume() {
        static_assert(std::is_integral_v<T> && std::is_unsigned_v<T> &&!std::is_same_v<T, bool>,"");
        T value = 0;
        constexpr size_t width = sizeof(T);
        const size_t n = std::min(width, remain());

        for (size_t i = 0; i < n; ++i) {
            value |= static_cast<T>(m_data[m_offset++])
                     << (i * 8);
        }
        return value;
    }

    /// this is for StringGen that needs to consume multiple consecutive bytes.
    std::string consumeBytes(size_t count) {
        count = std::min(count, remain());
        std::string result;
        result.reserve(count);

        for (size_t i = 0; i < count; ++i) {
            result.push_back(
                static_cast<char>(m_data[m_offset++])
            );
        }
        return result;
    }
private:
    const uint8_t* m_data;
    size_t m_size;
    size_t m_offset = 0;
};

// base inetrface for all compoable gnertors
template<typename T>
class FuzzGen {
public:
    using ValueType = T;

    virtual T generate(LLVMFuzzInput& input) const = 0;

    virtual ~FuzzGen() = default;
};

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
///
template<typename T>
class IntegralGen final : public FuzzGen<T> {
    static_assert(std::is_integral_v<T>, "");

public:
    T generate(LLVMFuzzInput& input) const override {
        return input.consume<T>();
    }
};

// generator for std::vector<Genertaor>, using compoitions,
// we define a gnertor for a std::vetcor<T> uisng the elments generators
// example of a genartor for a 2dmatrix
//  IntegralGen<int> intGen;
//
// VectorGen<IntegralGen<int>> vectorGen(intGen, 10);
//
// VectorGen<VectorGen<IntegralGen<int>>> matrixGen(vectorGen,5); // T here is int
//
// now the matrixGen can be fedded a an inpout compatible with libFuzzer
// directly without too muc code effort  to get the write data type form the libFuzzer compatible input
// LLVMFuzzInput input(data, size); //data and size are always comming for the fuzzer
// std::vetcor<int> vec = matrixGen.generate(input);
//
template<typename ElemGen>
class VectorGen final {
public:
    using T = typename ElemGen::ValueType;
    using ValueType = std::vector<T>;

    VectorGen(ElemGen elementGen, size_t maxElements)
        : m_elementGen(std::move(elementGen)),
          m_maxElements(maxElements) {}

    ValueType generate(LLVMFuzzInput& input) const{
        size_t limit = std::min(m_maxElements, size_t{255});

        size_t count =
            input.consume<uint8_t>() % (limit + 1);

        ValueType result;
        result.reserve(count);

        for (size_t i = 0; i < count; ++i) {
            result.push_back(m_elementGen.generate(input));
        }
        return result;
    }
private:
    ElemGen m_elementGen;
    size_t m_maxElements;
};

/// Generator for fixed size array from std::array
/// example hwo we generte an std::array<int, 5> from fuzzer input
/// ArrayGen<IntegralGen<int>, 5> gen{IntegralGen<int>{}};
///
/// LLVMFuzzInput input(data, size);
///
/// std::array<int, 5> values = gen.generate(input);
template<typename ElemGen, std::size_t N>
class ArrayGen : public FuzzGen<ElemGen>{
    public:
        using T = typename ElemGen::ValueType;
        using ValueType = std::array<T, N>;

        explicit  ArrayGen(ElemGen elementGen) : m_elementGen(elementGen){
        }

        ValueType generate(LLVMFuzzInput& input) const {
                ValueType result{};

                for (std::size_t i = 0; i < N; ++i) {
                    result[i] = m_elementGen.generate(input);
                }

                return result;
            }

    private:
        ElemGen m_elementGen;
};

class StringGen final : public FuzzGen<std::string>{
public:
    using ValueType = std::string;

    explicit StringGen(size_t maxLength = 256)
           : m_maxLength(maxLength) {}

    ValueType generate(LLVMFuzzInput& input) const override {
        size_t limit = std::min(m_maxLength,input.remain());
        if (limit == 0) {return {};}
        size_t length =input.consume<uint8_t>() % (limit + 1);
        return input.consumeBytes(length);
    };

private:
        size_t m_maxLength;

};

template<typename T>
class FloatingGen : public FuzzGen<T> {
    static_assert(std::is_floating_point_v<T>, "template para shoule be floating point");
      static_assert(
          std::is_same_v<T, float> ||
          std::is_same_v<T, double>
      );

    public:
          using ValueType = T;
          ValueType generate(LLVMFuzzInput& input) const override {
                  static_assert(std::numeric_limits<T>::is_iec559);

                  using Bits = std::conditional_t<
                      std::is_same_v<T, float>,
                      uint32_t,
                      uint64_t
                  >;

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
// FloatGen floatGen;
/// DoubleGen doubleGen;
///
/// float f = floatGen.generate(input);
/// double d = doubleGen.generate(input);
/// or if we want to use inside a vector
/// VectorGen<FloatGen> floatVectorGen(FloatGen{}, 100);
/// VectorGen<DoubleGen> doubleVectorGen(DoubleGen{}, 100);
///
class FloatGen final : public FloatingGen<float> {};
class DoubleGen final : public FloatingGen<double> {};

class BoolGen final : public FuzzGen<bool> {
public:
    bool generate(LLVMFuzzInput& input) const override {
        return (input.consume<uint8_t>() & 1) != 0;
    }
};

/// a std::set generator
/// #include <set>

/// Generator for std::set<T>
///
/// Example:
///   SetGen<IntegralGen<int>> gen(IntegralGen<int>{}, 20);
///
///   LLVMFuzzInput input(data, size);
///   std::set<int> values = gen.generate(input);
///
template<typename ElemGen>
class SetGen final : public FuzzGen<std::set<typename ElemGen::ValueType>> {
public:
    using T = typename ElemGen::ValueType;
    using ValueType = std::set<T>;

    explicit SetGen(
        ElemGen elementGen,
        size_t maxElements = 100
    )
        : m_elementGen(std::move(elementGen)),
          m_maxElements(maxElements) {}

    ValueType generate(LLVMFuzzInput& input) const override {
        const size_t limit =
            std::min(m_maxElements, size_t{255});

        const size_t count =
            input.consume<uint8_t>() % (limit + 1);

        ValueType result;

        for (size_t i = 0; i < count; ++i) {
            result.insert(
                m_elementGen.generate(input)
            );
        }

        return result;
    }

private:
    ElemGen m_elementGen;
    size_t m_maxElements;
};

/// Generator for std::map<Key, Value>
///
/// Example:
///   MapGen<IntegralGen<int>, StringGen> gen(
///       IntegralGen<int>{},
///       StringGen(128),
///       20
///   );
///
///   LLVMFuzzInput input(data, size);
///   std::map<int, std::string> values = gen.generate(input);
///
template<
    typename KeyGen,
    typename MappedGen,
    typename Compare = std::less<typename KeyGen::ValueType>
>
class MapGen final
    : public FuzzGen<
          std::map<
              typename KeyGen::ValueType,
              typename MappedGen::ValueType,
              Compare
          >
      > {
public:
    using Key = typename KeyGen::ValueType;
    using Mapped = typename MappedGen::ValueType;
    using ValueType = std::map<Key, Mapped, Compare>;

    explicit MapGen(
        KeyGen keyGen,
        MappedGen mappedGen,
        size_t maxElements = 100,
        Compare compare = Compare{}
    )
        : m_keyGen(std::move(keyGen)),
          m_mappedGen(std::move(mappedGen)),
          m_maxElements(maxElements),
          m_compare(std::move(compare)) {}

    ValueType generate(LLVMFuzzInput& input) const override {
        const size_t limit =
            std::min(m_maxElements, size_t{255});

        const size_t count =
            input.consume<uint8_t>() % (limit + 1);

        ValueType result(m_compare);

        for (size_t i = 0; i < count; ++i) {
            Key key = m_keyGen.generate(input);
            Mapped value = m_mappedGen.generate(input);

            result.insert_or_assign(
                std::move(key),
                std::move(value)
            );
        }

        return result;
    }

private:
    KeyGen m_keyGen;
    MappedGen m_mappedGen;
    size_t m_maxElements;
    Compare m_compare;
};

/// this is rellay for custom generators when we have some kind of structure
/// and would define our proper genertaor type that generate a custom data struct from a raw
/// bytes data
/// auto userGen = ConstructGen<User>(IntegralGen<int>{},StringGen{128},BoolGen{});
/// T is the retrun type to generate to the elment can be a struct define in user code
/// Note T must be constructible from the generated arguments.
/// note the given class shoule have a constructor to construct it from it own argument eg
/// /**
/// class Request {
// public:
//     Request(
//         int id,
//         std::string payload,
//         bool enabled
//     ) ------------------------->>>>>> required
//         : id_(id),
//           payload_(std::move(payload)),
//           enabled_(enabled) {}
//
// private:
//     int id_;
//     std::string payload_;
//     bool enabled_;
// };
template<typename T, typename... Gens>
class ConstructGen final : public FuzzGen<T> {
public:
    using ValueType = T;

    explicit ConstructGen(Gens... generators)
            : m_generators(std::move(generators)...) {}

    ValueType generate(LLVMFuzzInput& input) const override {
        return generateImpl(input,std::index_sequence_for<Gens...>{});
    }

private:
    template<std::size_t... I>
     // Generate constructor arguments in tuple order.
        ValueType generateImpl(
            LLVMFuzzInput& input,
            std::index_sequence<I...>
        ) const {
            auto args = std::tuple<typename Gens::ValueType...>{
                std::get<I>(m_generators).generate(input)...
            };

            return std::make_from_tuple<T>(std::move(args));
        }

   std::tuple<Gens...> m_generators;
};
