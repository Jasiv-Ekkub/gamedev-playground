#ifndef ECS_HH
#define ECS_HH

#include <array>
#include <bitset>

using entity_t = std::uint32_t;

class ECS
{
    std::array<T, N> data;
    

    template<typename T, int N>
    class Component
    {
        std::array<T, N> data;
    };
};

#endif //ECS_HH
