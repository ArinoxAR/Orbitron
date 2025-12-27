// game.cpp

#include "game.hpp"

namespace Orbitron
{
    namespace utils
    {
        inline bool load_texture(Texture& texture, const std::string& path)
        {
            texture = LoadTexture(path.c_str());
            if (!IsTextureValid(texture))
            {
                TraceLog(LOG_ERROR, "Failed to load texture: %s", path.c_str());
                return false;
            }
            return true;
        }
    }

    bool Game::initialize()
    {
        m_screen_size = { (float)GetScreenWidth(), (float)GetScreenHeight() };

        if (!utils::load_texture(m_player_tex, "assets/textures/playerShip2_green.png")) return false;
        if (!utils::load_texture(m_projectile_tex, "assets/textures/laserGreen05.png")) return false;
        if (!utils::load_texture(m_background_tex, "assets/textures/blue.png")) return false;

        // Enemy textures
        if (!utils::load_texture(m_enemy_straight_tex[0], "assets/textures/enemyBlack1.png")) return false;
        if (!utils::load_texture(m_enemy_straight_tex[1], "assets/textures/enemyGreen5.png")) return false;

        if (!utils::load_texture(m_enemy_zigzag_tex[0], "assets/textures/enemyBlue3.png")) return false;
        if (!utils::load_texture(m_enemy_zigzag_tex[1], "assets/textures/enemyRed4.png")) return false;

        // Sounds
        m_player_shoot = LoadSound("assets/sounds/laserRetro_000.ogg");
        if (!IsSoundValid(m_player_shoot))
            TraceLog(LOG_ERROR, "Shoot sound failed to load");

        m_enemy_explode = LoadSound("assets/sounds/explosionCrunch_003.ogg");
        if (!IsSoundValid(m_enemy_explode))
            TraceLog(LOG_ERROR, "Explode sound failed to load");

        m_player_hit = LoadSound("assets/sounds/explosionCrunch_004.ogg");
        if (!IsSoundValid(m_player_hit))
            TraceLog(LOG_ERROR, "Hit sound failed to load");

        m_player.m_transform.set_position(m_screen_size * 0.5f);
        m_player.m_sprite.set_texture(m_player_tex);
        m_player.m_sprite.set_source({ 0,0,(float)m_player_tex.width,(float)m_player_tex.height });
        m_player.m_sprite.set_origin({ 0.5f,0.5f });

        return true;
    }

    void Game::shutdown() 
    {
        UnloadSound(m_player_shoot);
        UnloadSound(m_enemy_explode);
        UnloadSound(m_player_hit);
        CloseAudioDevice();
    
    }

    bool Game::is_running() const { return m_running; }

    void Game::poll_input()
    {
        m_input.poll_input();

        //  Menu Book
        if (m_state == GameState::Menu)
        {
            if (IsKeyPressed(KEY_ENTER))
                m_state = GameState::Play;

            if (IsKeyPressed(KEY_ESCAPE))
                m_running = false;

            return;
        }

        //  Game Over Screen + Restart/Quit
        if (m_state == GameState::GameOver)
        {
            if (IsKeyPressed(KEY_R))
            {
                m_score = 0;
                m_lives = 3;
                m_projectiles.clear();
                m_enemy_straight.clear();
                m_enemy_zigzag.clear();
                m_state = GameState::Play;
            }

            if (IsKeyPressed(KEY_ESCAPE))
                m_running = false;

            return;
        }

        // Spawn projectile
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && m_fire_timer <= 0.0f)
        {
            Vector2 spawn_pos = m_player.m_transform.m_position;
            spawn_pos.y -= m_player.m_sprite.m_source.height * 0.5f;

            m_projectiles.emplace_back(m_projectile_tex, spawn_pos);
            PlaySound(m_player_shoot);

            m_fire_timer = FIRE_COOLDOWN;
        }
    }

    void Game::update(float dt)
    {
        //GameState
        if (m_state != GameState::Play)
            return;

		//fire timer
		m_fire_timer -= dt;

        //player
        m_player.update(m_input, dt);
        m_player.keep_inside_screen(m_screen_size);

        //enemy spawn
        m_spawn_timer += dt;

        if (m_spawn_timer >= 1.3f)
        {
            m_spawn_timer = 0.0f;

            float x = (float)GetRandomValue(50, (int)m_screen_size.x - 50);

            if (GetRandomValue(0, 1) == 0)
            {
                int i = GetRandomValue(0, 1);
                m_enemy_straight.emplace_back(
                    m_enemy_straight_tex[i],
                    Vector2{ x, -50.0f }
                );
            }
            else
            {
                int i = GetRandomValue(0, 1);
                m_enemy_zigzag.emplace_back(
                    m_enemy_zigzag_tex[i],
                    Vector2{ x, -50.0f }
                );
            }
        }

        // enemy-projectile collision
        for (auto& p : m_projectiles)
        {
            Rectangle pRect{
                p.m_position.x - 5,
                p.m_position.y - 5,
                10,
                10
            };

            for (auto& e : m_enemy_straight)
            {
                if (e.m_alive && p.m_alive && CheckCollisionRecs(pRect, e.get_bounds()))
                {
                    e.m_alive = false;
					p.m_alive = false;
                    m_score += 100;
                    PlaySound(m_enemy_explode);
                }
            }

            for (auto& e : m_enemy_zigzag)
            {
                if (e.m_alive && p.m_alive && CheckCollisionRecs(pRect, e.get_bounds()))
                {
                    e.m_alive = false;
					p.m_alive = false;
                    m_score += 150;
                    PlaySound(m_enemy_explode);
                }
            }
        }

        //  player-enemy collision
        Rectangle playerRect
        {
            m_player.m_transform.m_position.x - 32,
            m_player.m_transform.m_position.y - 32,64,64
        };

        for (auto& e : m_enemy_straight)
        {
            if (e.m_alive && CheckCollisionRecs(playerRect, e.get_bounds()))
            {
                e.m_alive = false;
                m_lives--;
                PlaySound(m_player_hit);
            }
        }


        for (auto& e : m_enemy_zigzag)
        {
            if (e.m_alive && CheckCollisionRecs(playerRect, e.get_bounds()))
            {
                e.m_alive = false;
                m_lives--;
                PlaySound(m_player_hit);
            }
        }



        //  projectile 
        for (auto& p : m_projectiles) p.update(dt);

        m_projectiles.erase(
            std::remove_if(
                m_projectiles.begin(),
                m_projectiles.end(),
                [&](const Projectile& p) { return !p.m_alive || p.is_offscreen((int)m_screen_size.x, (int)m_screen_size.y); }
            ),
            m_projectiles.end());

            for (auto& e : m_enemy_straight) e.update(dt);
        for (auto& e : m_enemy_zigzag) e.update(dt);

        //  enemy dlt
        m_enemy_straight.erase(
            std::remove_if(
                m_enemy_straight.begin(),
                m_enemy_straight.end(),
                [&](const EnemyStraight& e)
                {
                    return !e.m_alive || e.is_offscreen((int)m_screen_size.y);
                }),
            m_enemy_straight.end()
        );

        m_enemy_zigzag.erase(
            std::remove_if(
                m_enemy_zigzag.begin(),
                m_enemy_zigzag.end(),
                [&](const EnemyZigZag& e)
                {
                    return !e.m_alive || e.is_offscreen((int)m_screen_size.y);
                }),
            m_enemy_zigzag.end()
        );

        // Win or Loss
        if (m_score >= SCORE_TO_WIN)
        {
            m_player_won = true;
            m_state = GameState::GameOver;
        }
        else if (m_lives <= 0)
        {
            m_player_won = false;
            m_state = GameState::GameOver;
        }


    }

    void Game::draw()
    {
        BeginDrawing();
        ClearBackground(m_clear_color);

        // Draw Menu Screen
        if (m_state == GameState::Menu)
        {
            DrawText("ORBITRON", 520, 250, 40, WHITE);
            DrawText("ENTER - Play", 520, 320, 20, GREEN);
            DrawText("ESC - Quit", 520, 350, 20, RED);
            EndDrawing();
            return;
        }

        // Draw background
        DrawTextureEx(m_background_tex, { 0,0 }, 0.0f, m_screen_size.x / m_background_tex.width, WHITE);

        // Draw player
        m_player.draw();

        // Draw projectiles
        for (auto& p : m_projectiles) p.draw();

        // Draw enemy
        for (auto& e : m_enemy_straight) e.draw();
        for (auto& e : m_enemy_zigzag) e.draw();

        DrawText(TextFormat("Score: %d", m_score), 20, 20, 20, WHITE);
        DrawText(TextFormat("Lives: %d", m_lives), 20, 45, 20, RED);
        DrawText(TextFormat("Score to Win: %d", SCORE_TO_WIN), 20, 70, 20, GREEN);

        // Draw Game Over Screen
        if (m_state == GameState::GameOver)
        {
            if (m_player_won)
            {
				DrawText("YOU WIN!", 520, 260, 40, GREEN);
            }
            else
            {
				DrawText("GAME OVER", 520, 260, 40, RED);
            }
            DrawText(TextFormat("Final Score: %d", m_score), 520, 310, 20, WHITE);
            DrawText("R - Restart", 520, 350, 20, GREEN);
            DrawText("ESC - Quit", 520, 380, 20, WHITE);
        }


        EndDrawing();
    }
}
