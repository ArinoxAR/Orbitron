// projectile.cpp

#include "projectile.hpp"

namespace Orbitron
{
    Projectile::Projectile(Texture tex, Vector2 start)
        : m_texture(tex), m_position(start)
    {
    }

    void Projectile::update(float dt)
    {
        m_position += m_direction * SPEED * dt;
    }

    void Projectile::draw() const
    {
        Rectangle src{ 0,0,(float)m_texture.width,(float)m_texture.height };
        Vector2 origin{ src.width * 0.5f, src.height * 0.5f };
        Rectangle dest{ m_position.x, m_position.y, src.width, src.height };
        DrawTexturePro(m_texture, src, dest, origin, m_rotation, WHITE);
    }

    bool Projectile::is_offscreen(int screen_width, int screen_height) const
    {
        return (m_position.x < 0 || m_position.x > screen_width ||
            m_position.y < 0 || m_position.y > screen_height);
    }
}
