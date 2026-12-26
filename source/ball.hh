#ifndef BALL_HH
#define BALL_HH

#include <SDL3/SDL.h>
#include <cstdlib>

class Ball
{
    SDL_FPoint  m_position;
    SDL_FPoint  m_velocity;
    float       m_radius;
    
    public:

    const SDL_FPoint &getPosition() const { return m_position; }
    const SDL_FPoint &getVelocity() const { return m_velocity; }

    void setPosition(SDL_FPoint position) { m_position = position; }
    void setVelocity(SDL_FPoint velocity) { m_velocity = velocity; }

    Ball(SDL_FPoint position, float radius):
        m_position(position),
        m_velocity(),
        m_radius(radius)
    {}

    void update(float delta_time);
    void draw(SDL_Renderer* renderer);
};

#endif //BALL_HH
