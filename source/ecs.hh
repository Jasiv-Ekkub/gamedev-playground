#ifndef ECS_HH
#define ECS_HH

#include <cstdlib>
#include <array>
#include <bitset>
#include <stdexcept>

struct TestComponent
{
    int data = 1000;
};

using entity_t = uint32_t;

template<int N, typename... Ts>
class ECS
{
    static constexpr size_t ComponentCount = sizeof...(Ts);

    template<typename T>
    class Component
    {
        public:
        std::array<T, N> data;
    };

    std::array<std::bitset<ComponentCount>, N> entity_mask;
    std::tuple<Component<Ts>...> components;

    public:

    template<size_t I>
    void SetProperty(entity_t entity, const auto& property)
    {
        entity_mask[entity] |= std::bitset<ComponentCount>(1<<I);
        std::get<I>(components).data[entity] = property;
    }

    template<size_t I>
    const auto& GetProperty(entity_t entity)
    {
        if((entity_mask[entity] & std::bitset<ComponentCount>(1<<I)) == 0)
            throw std::runtime_error("Entity has missing property");
        return std::get<I>(components).data[entity];
    }
};

#endif //ECS_HH
