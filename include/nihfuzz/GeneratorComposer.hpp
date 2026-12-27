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

#ifndef GENERATORCOMPOSER_HPP
#define GENERATORCOMPOSER_HPP

#include "LLVMFuzzGenerator.hpp"
#include "LLVMFuzzInput.hpp"
#include <tuple>

namespace LLVMFuzz
{

    /// this is rellay for custom generators when we have some kind of structure
    /// and would define our proper genertaor type that generate a custom data
    /// struct from a raw bytes data auto userGen =
    /// GeneratorComposer<User>(IntegralGen<int>{},StringGen{128},BoolGen{}); T
    /// is the retrun type to generate to the elment can be a struct define in
    /// user code Note T must be constructible from the generated arguments.
    /// note the given class shoule have a constructor to construct it from it
    /// own argument eg
    /// /**
    /// class Request {
    // public:
    // Request(
    // int id,
    // std::string payload,
    // bool enabled
    // ) ------------------------->>>>>> required
    // : id_(id),
    //   payload_(std::move(payload)),
    //   enabled_(enabled) {}
    //
    // private:
    // int id_;
    // std::string payload_;
    // bool enabled_;
    // };
    template <typename T, typename... Gens>
    class GeneratorComposer final : public LLVMFuzzGenerator<T>
    {
      public:
        explicit GeneratorComposer(Gens... generators)
            : m_generators(std::move(generators)...)
        {
        }

        T generate(LLVMFuzzInput &input) const override
        {
            return generateImpl(input, std::index_sequence_for<Gens...>{});
        }

      private:
        template <std::size_t... I>
        // Generate constructor arguments in tuple order.
        T generateImpl(LLVMFuzzInput &input, std::index_sequence<I...>) const
        {
            auto args = std::tuple<typename Gens::ValueType...>{
                std::get<I>(m_generators).generate(input)...};
            return std::make_from_tuple<T>(std::move(args));
        }

        std::tuple<Gens...> m_generators;
    };

}; // namespace LLVMFuzz

#endif // GENERATORCOMPOSER_HPP
