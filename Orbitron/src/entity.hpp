// entity.hpp

#pragma once
#include "component.hpp"

namespace Orbitron
{
    struct Player
    {
        static constexpr float MOVE_SPEED = 300.0f;

        Transform m_transform;
        Sprite m_sprite;
        float m_rotation = 0.0f;

        void update(const InputAction& input, float dt);
        void keep_inside_screen(const Vector2& screen_size);
        void draw() const;
    };
}
