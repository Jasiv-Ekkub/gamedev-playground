#ifndef GAME_HH
#define GAME_HH

#include <SDL3/SDL.h>

#include "ecs.hh"

class Game
{
    ECS<1024, int, double> ecs{};

    public:

    Game()
    {
        ecs.SetProperty<0>(0, 2137);
        ecs.SetProperty<1>(0, 4.20);
        
    }

    void update(const float delta_time, const bool *keyboard_state)
    {
        if(keyboard_state[SDL_SCANCODE_SPACE])
        {
            SDL_Log("test: %i", ecs.GetProperty<0>(0));
            SDL_Log("test: %f", ecs.GetProperty<1>(0));
        }
    }

    void draw(SDL_Renderer *renderer)
    {
    }
};

#endif //GAME_HH
