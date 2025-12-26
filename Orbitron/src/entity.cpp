// entity.cpp

#include "entity.hpp"

namespace Orbitron
{
    void Player::update(const InputAction& input, float dt)
    {
        Vector2 dir = input.get_movement_direction();
        m_transform.m_position += dir * MOVE_SPEED * dt;
    }

    void Player::keep_inside_screen(const Vector2& screen_size)
    {
        const float half_w = m_sprite.m_source.width * 0.5f;
        const float half_h = m_sprite.m_source.height * 0.5f;

        m_transform.m_position.x = Clamp(m_transform.m_position.x, half_w, screen_size.x - half_w);
        m_transform.m_position.y = Clamp(m_transform.m_position.y, half_h, screen_size.y - half_h);
    }

    void Player::draw() const
    {
        m_sprite.draw(m_transform);
    }
}
