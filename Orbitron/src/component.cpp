// component.cpp

#include "component.hpp"

namespace Orbitron
{
    void InputAction::poll_input()
    {
        m_left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
        m_right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
        m_up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
        m_down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
    }

    Vector2 InputAction::get_movement_direction() const
    {
        Vector2 dir{};
        if (m_left)  dir.x -= 1;
        if (m_right) dir.x += 1;
        if (m_up)    dir.y -= 1;
        if (m_down)  dir.y += 1;
        return Vector2Normalize(dir);
    }

    void Sprite::set_texture(Texture texture) { m_texture = texture; }
    void Sprite::set_source(Rectangle src) { m_source = src; }
    void Sprite::set_origin(Vector2 origin) { m_origin = { m_source.width * origin.x, m_source.height * origin.y }; }
    void Sprite::set_tint(Color tint) { m_tint = tint; }

    void Sprite::draw(const Transform& transform) const
    {
        DrawTexturePro(
            m_texture,
            m_source,
            { transform.m_position.x, transform.m_position.y, m_source.width, m_source.height },
            m_origin,
            m_rotation,
            m_tint
        );
    }
}
