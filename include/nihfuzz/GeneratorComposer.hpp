
/// this is rellay for custom generators when we have some kind of structure
/// and would define our proper genertaor type that generate a custom data
/// struct from a raw bytes data auto userGen =
/// ConstructGen<User>(IntegralGen<int>{},StringGen{128},BoolGen{}); T is
/// the retrun type to generate to the elment can be a struct define in user
/// code Note T must be constructible from the generated arguments. note the
/// given class shoule have a constructor to construct it from it own
/// argument eg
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
class FUZZ_API ConstructGen final : public FuzzGen<T>
{
  public:
    using ValueType = T;

    explicit ConstructGen(Gens... generators)
        : m_generators(std::move(generators)...)
    {
    }

    ValueType generate(LLVMFuzzInput &input) const override
    {
        return generateImpl(input, std::index_sequence_for<Gens...>{});
    }

  private:
    template <std::size_t... I>
    // Generate constructor arguments in tuple order.
    ValueType generateImpl(LLVMFuzzInput &input,
                           std::index_sequence<I...>) const
    {
        auto args = std::tuple<typename Gens::ValueType...>{
            std::get<I>(m_generators).generate(input)...};
        return std::make_from_tuple<T>(std::move(args));
    }

    std::tuple<Gens...> m_generators;
};