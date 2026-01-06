// game.hpp

#pragma once
#include "component.hpp"
#include "entity.hpp"
#include "projectile.hpp"
#include "enemy.hpp"
#include <vector>

enum class GameState
{
    Menu,
    Play,
	PlayerHit,
    GameOver
};

namespace Orbitron
{
    class Game
    {
    public:
        Game() = default;
        bool initialize();
        void shutdown();
        bool is_running() const;
        void poll_input();
        void update(float dt);
        void draw();

    private:

        static constexpr int SCORE_TO_WIN = 1500;
        static constexpr float FIRE_COOLDOWN = 0.5f;

        bool m_running = true;
        Color m_clear_color = BLACK;
        Vector2 m_screen_size{ 1280, 720 };

        Texture m_player_tex;
        Texture m_projectile_tex;
        Texture m_enemy_projectile_tex;
        Texture m_background_tex;
        Texture m_enemy_straight_tex[2];
        Texture m_enemy_zigzag_tex[2];

        Sound m_player_shoot;
        Sound m_enemy_explode;
        Sound m_player_hit;

        InputAction m_input;
        Player m_player;
        std::vector<Projectile> m_projectiles;
        std::vector<EnemyStraight> m_enemy_straight;
        std::vector<EnemyZigZag> m_enemy_zigzag;

        GameState m_state = GameState::Menu;
        int m_score = 0;
        int m_lives = 3;

		Vector2 m_camera_shake_offset = { 0,0 };
		float m_camera_shake_timer = 0.0f;
		float m_camera_shake_strength = 0.0f;

        float m_spawn_timer = 0.0f;
        float m_fire_timer = 0.0f;
        float m_hit_timer = 0.0f;
		float m_hit_pause_timer = 0.0f;
		float m_player_hit_flash = 0.0f;

		bool m_hit_pause = false;
		bool m_player_won = false;
    };
}
