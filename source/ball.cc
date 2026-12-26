#include "ball.hh"

void Ball::update(float delta_time)
{
    m_position.x += m_velocity.x * delta_time;
    m_position.y += m_velocity.y * delta_time;
}

void Ball::draw(SDL_Renderer* renderer)
{
    SDL_FRect rect{
        m_position.x - m_radius,
        m_position.y - m_radius,
        2 * m_radius,
        2 * m_radius,
    };
    SDL_RenderFillRect(renderer, &rect);
}
