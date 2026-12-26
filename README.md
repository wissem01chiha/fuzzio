This is nihfuzz fuzzzing generator tool

nihfuzz is a small lighweight  utilty scripts to gnerte fuzzing haresses inspired from [nihtest](https://github.com/nih-at/nihtest) it uses a small description fiel format for the targte api function, the input to fuzz, and genarte asmall wrapper harness for libFuzzer (the one currently supported) and related buidl files to make it easier to maintain fuzzing inputs

nihfuzz is maintly writing in lua and uses a simple .fuzztest file format to describe the targte fuzzer, which is  
are [toml]() based file 

- Generators:
 nihfuzz has some default 


Usful Refrences :
- [FuzzGen - USENIX Security 2020]()