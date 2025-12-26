// component.hpp

#pragma once
#include "common.hpp"

namespace Orbitron
{
    struct InputAction
    {
        void poll_input();
        Vector2 get_movement_direction() const;

        bool m_left = false;
        bool m_right = false;
        bool m_up = false;
        bool m_down = false;
    };

    struct Transform
    {
        Transform() = default;
        Transform(Vector2 pos) : m_position(pos) {}
        void set_position(Vector2 pos) { m_position = pos; }
        Vector2 m_position = {};
    };

    struct Sprite
    {
        Texture m_texture = {};
        Rectangle m_source = {};
        Vector2 m_origin = {};
        Color m_tint = WHITE;
        float m_rotation = 0.0f;

        void set_texture(Texture texture);
        void set_source(Rectangle src);
        void set_origin(Vector2 origin);
        void set_tint(Color tint);
        void draw(const Transform& transform) const;
    };
}
