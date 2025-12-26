//enemy.cpp

#include "enemy.hpp"

namespace Orbitron
{
    EnemyStraight::EnemyStraight(Texture tex, Vector2 pos)
        : m_texture(tex), m_position(pos)
    {
    }

    void EnemyStraight::update(float dt)
    {
        m_position.y += SPEED * dt;
    }

    void EnemyStraight::draw() const
    {
        DrawTexture(
            m_texture,
            (int)m_position.x - m_texture.width / 2,
            (int)m_position.y - m_texture.height / 2,
            WHITE
        );
    }

    Rectangle EnemyStraight::get_bounds() const
    {
        return {
            m_position.x - m_texture.width * 0.5f,
            m_position.y - m_texture.height * 0.5f,
            (float)m_texture.width,
            (float)m_texture.height
        };
    }

    bool EnemyStraight::is_offscreen(int screen_height) const
    {
        return m_position.y > screen_height + m_texture.height;
    }

    EnemyZigZag::EnemyZigZag(Texture tex, Vector2 pos)
        : m_texture(tex), m_position(pos)
    {
    }

    void EnemyZigZag::update(float dt)
    {
        m_time += dt;
        m_position.y += SPEED * dt;
        m_position.x += sinf(m_time * 4.0f) * 120.0f * dt;
    }

    void EnemyZigZag::draw() const
    {
        DrawTexture(
            m_texture,
            (int)m_position.x - m_texture.width / 2,
            (int)m_position.y - m_texture.height / 2,
            WHITE
        );
    }

    Rectangle EnemyZigZag::get_bounds() const
    {
        return {
            m_position.x - m_texture.width * 0.5f,
            m_position.y - m_texture.height * 0.5f,
            (float)m_texture.width,
            (float)m_texture.height
        };
    }

    bool EnemyZigZag::is_offscreen(int screen_height) const
    {
        return m_position.y > screen_height + m_texture.height;
    }
}
