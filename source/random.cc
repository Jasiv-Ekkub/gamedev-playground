#include "random.hh"

constexpr float PI = 3.1415926535;
constexpr float PIx2 = PI*2;

SDL_FPoint getRandomFPoint(float distance)
{
    float angle = SDL_randf() * PIx2;

    return SDL_FPoint{
            SDL_cosf(angle) * distance,
            SDL_sinf(angle) * distance
        };

}
