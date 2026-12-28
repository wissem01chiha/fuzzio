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

    // generator for std::vector<Genertaor>, using compoitions,
    // we define a gnertor for a std::vetcor<T> uisng the elments generators
    // example of a genartor for a 2dmatrix
    //  IntegralGen<int> intGen;
    //
    // VectorBasedGenerator<IntegralGen<int>> vectorGen(intGen, 10);
    //
    // VectorBasedGenerator<VectorBasedGenerator<IntegralGen<int>>>
    // matrixGen(vectorGen,5); // T here is int
    //
    // now the matrixGen can be fedded a an inpout compatible with libFuzzer
    // directly without too muc code effort  to get the write data type form the
    // libFuzzer compatible input LLVMFuzzInput input(data, size); //data and
    // size are always comming for the fuzzer std::vetcor<int> vec =
    // matrixGen.generate(input);
    template <typename ElementGenerator>
    class VectorBasedGenerator final
    {
      public:
        using T = typename ElementGenerator::ValueType;
        using ValueType = std::vector<T>;

        VectorBasedGenerator(ElementGenerator elementGen, size_t maxElements)
            : m_elementGen(std::move(elementGen)), m_maxElements(maxElements)
        {
        }

        ValueType generate(LLVMFuzzInput &input) const
        {
            size_t limit = std::min(m_maxElements, size_t{255});
            size_t count = input.consume<uint8_t>() % (limit + 1);
            ValueType result;
            result.reserve(count);
            for (size_t i = 0; i < count; ++i)
            {
                result.push_back(m_elementGen.generate(input));
            }
            return result;
        }

      private:
        ElementGenerator m_elementGen;
        size_t m_maxElements;
    };

}; // namespace LLVMFuzz