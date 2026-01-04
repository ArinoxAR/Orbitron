//enemy.hpp

#pragma once
#include "common.hpp"

namespace Orbitron
{
    struct EnemyStraight
    {
        static constexpr float SPEED = 160.0f;

        Texture m_texture;
        Vector2 m_position;
        bool m_alive = true;

        EnemyStraight(Texture tex, Vector2 pos);

		float m_shoot_timer = 0.0f;

        void update(float dt);
        void draw() const;
        Rectangle get_bounds() const;
        bool is_offscreen(int screen_height) const;
    };

    struct EnemyZigZag
    {
        static constexpr float SPEED = 140.0f;

        Texture m_texture;
        Vector2 m_position;
        float m_time = 0.0f;
        bool m_alive = true;

        EnemyZigZag(Texture tex, Vector2 pos);

		float m_shoot_timer = 0.0f;

        void update(float dt);
        void draw() const;
        Rectangle get_bounds() const;
        bool is_offscreen(int screen_height) const;
    };
}
