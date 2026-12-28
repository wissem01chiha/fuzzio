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

#ifndef LLVMFUZZTRACE_HPP
#define LLVMFUZZTRACE_HPP

#include <string>
#include <cstdint>
#include <vector>
#include <iostream>

namespace LLVMFuzz
{

    struct LLVMFuzzTraceEvent
    {
        std::string path;
        std::string generator;
        size_t offset;
        size_t bytesConsumed;
        std::string value;
    };

    class LLVMFuzzTrace final
    {
    public:
        void record(LLVMFuzzTraceEvent event)
        {
            events.push_back(std::move(event));
        }

        const auto& getEvents() const
        {
            return events;
        }

        void print(std::ostream){

        }
    private:
        std::vector<LLVMFuzzTraceEvent> events;
    };

}; // namespace LLVMFuzz

#endif // LLVMFUZZTRACE_HPP