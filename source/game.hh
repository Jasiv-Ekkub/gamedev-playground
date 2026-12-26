#ifndef GAME_HH
#define GAME_HH

#include <SDL3/SDL.h>

#include "ball.hh"
#include "random.hh"

class Game
{

    Ball m_ball;
    float time = 0;

    public:

    Game() : m_ball{{50, 50}, 30}
    {
    }

    void update(const float delta_time, const bool *keyboard_state)
    {
        time += delta_time;
        if(time > 1)
        {
            time -= 1;
            m_ball.setVelocity(getRandomFPoint(100));
        }
        m_ball.update(delta_time);
    }

    void draw(SDL_Renderer *renderer)
    {
        m_ball.draw(renderer);
    }
};

#endif //GAME_HH
