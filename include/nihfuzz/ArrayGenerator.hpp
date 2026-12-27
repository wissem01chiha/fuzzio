
/// Generator for fixed size array from std::array
/// example hwo we generte an std::array<int, 5> from fuzzer input
/// ArrayGen<IntegralGen<int>, 5> gen{IntegralGen<int>{}};
///
/// LLVMFuzzInput input(data, size);
///
/// std::array<int, 5> values = gen.generate(input);
template <typename ElemGen, std::size_t N>
class ArrayGen : public FuzzGen<ElemGen>
{
  public:
    using T = typename ElemGen::ValueType;
    using ValueType = std::array<T, N>;

    explicit ArrayGen(ElemGen elementGen) : m_elementGen(elementGen) {}

    ValueType generate(LLVMFuzzInput &input) const
    {
        ValueType result{};
        for (std::size_t i = 0; i < N; ++i)
        {
            result[i] = m_elementGen.generate(input);
        }
        return result;
    }

  private:
    ElemGen m_elementGen;
};
