-- Copyright 2027-2026 Wissem Chiha
--
-- Licensed under the Apache License, Version 2.0 (the "License");
-- you may not use this file except in compliance with the License.
-- You may obtain a copy of the License at
--
--    http://www.apache.org/licenses/LICENSE-2.0
--
-- Unless required by applicable law or agreed to in writing, software
-- distributed under the License is distributed on an "AS IS" BASIS,
-- WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
-- See the License for the specific language governing permissions and
-- limitations under the License.

local version = "0.1.0"
local author  = "Wissem Chiha"
local LibFuzzerURL = "https://releases.llvm.org/3.8.1/docs/LibFuzzer.html"

-- these are the curently supported configuration parameters keywords 
-- and their default values in fuzzio anything else will be ignored
-- in parsing
local configs_table = {["corpus"]="", ["ignore_crashes"]=1, ["artifact_prefix"]="", 
["seed"]="3918206239",["max_len"]="1638487", ["only_ascii"]=1, ["mutate_depth"]=5,
["max_total_time"]=1000, ["jobs"]=1,["print_final_stats"]=1,["enable_tracing"]=0}

-- opens fuzzio configuration file in read mode
conf_file = io.open("./fuzzio.conf", "r")
-- read the global fuzzing configuration file
local f = assert(conf_file)

-- start reading the configuration file 
print(f:read())
  print(f:read("*a"))
-- close file handler
f:close()


