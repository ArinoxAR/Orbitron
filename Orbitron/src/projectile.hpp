// projectile.hpp

#pragma once
#include "common.hpp"

enum class ProjectileOwner
{
    Player,
	Enemy
};
namespace Orbitron
{
    struct Projectile
    {
        static constexpr float SPEED = 500.0f;

        Texture m_texture;
        Vector2 m_position;
        Vector2 m_direction{ 0, -1 }; // always up
        float m_rotation = -90.0f;   // facing up
		bool m_alive = true;

		ProjectileOwner m_owner = ProjectileOwner::Player;

        Projectile() = default;
        Projectile(Texture tex, Vector2 start);

        void update(float dt);
        void draw() const;
        bool is_offscreen(int screen_width, int screen_height) const;
    };
}
