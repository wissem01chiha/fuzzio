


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
    template <typename T>
    class IntegralGen final : public FuzzGen<T>
    {
        static_assert(std::is_integral_v<T>, "");

      public:
        T generate(LLVMFuzzInput &input) const override
        {
            return input.consume<T>();
        }
    };