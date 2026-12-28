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

#ifndef FUZZIO_HPP
#define FUZZIO_HPP

#define FUZZIO_VERSION_MAJOR 0
#define FUZZIO_VERSION_MINOR 1
#define FUZZIO_VERSION_PATCH 0

#include "fuzzio/ArrayBasedGenerator.hpp"
#include "fuzzio/Base64StringGenerator.hpp"
#include "fuzzio/BooleanGenerator.hpp"
#include "fuzzio/CSVStringGenerator.hpp"
#include "fuzzio/GeneratorComposer.hpp"
#include "fuzzio/IntegralGenerator.hpp"
#include "fuzzio/JsonBasedGenerator.hpp"
#include "fuzzio/LLVMFuzzGenerator.hpp"
#include "fuzzio/LLVMFuzzInput.hpp"
#include "fuzzio/MapBasedGenerator.hpp"
#include "fuzzio/PalindromeStringGenerator.hpp"
#include "fuzzio/RandomLengthStringGenerator.hpp"
#include "fuzzio/SizeBasedGenerator.hpp"
#include "fuzzio/UTF8StringGenerator.hpp"
#include "fuzzio/VectorBasedGenerator.hpp"
#include "fuzzio/XmlBasedGenerator.hpp"

#endif // FUZZIO_HPP
