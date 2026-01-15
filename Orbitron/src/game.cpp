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
        if (!utils::load_texture(m_enemy_projectile_tex, "assets/textures/laserRed01.png")) return false;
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

		//  Player Hit Screen
        if (m_state == GameState::PlayerHit)
        {
            if (IsKeyPressed(KEY_F) && m_lives > 0)
            {
                m_projectiles.clear();
                m_enemy_straight.clear();
                m_enemy_zigzag.clear();
                m_state = GameState::Play;
            }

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

		// Hit Pause
        if (m_hit_pause)
        {
            m_hit_pause_timer += dt;
            if (m_hit_pause_timer >= 0.1f) // pause for 0.1 seconds
            {
                m_hit_pause = false;
                m_hit_pause_timer = 0.0f;
            }
            else
            {
                return; // skip the rest of the update
            }
		}

		// Camera Shake
        if (m_camera_shake_timer > 0.0f)
        {
            m_camera_shake_timer -= dt;
            m_camera_shake_offset.x = GetRandomValue(-100, 100) / 100.0f * m_camera_shake_strength;
            m_camera_shake_offset.y = GetRandomValue(-100, 100) / 100.0f * m_camera_shake_strength;
        }
        else
        {
            m_camera_shake_offset = { 0,0 };
        }

		// Player Hit Flash
        if (m_player_hit_flash > 0.0f)
        {
            m_player_hit_flash -= dt;
        }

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

        // enemy-projectile collision
        for (auto& p : m_projectiles)
        {
            if (!p.m_alive || p.m_owner != ProjectileOwner::Player)
				continue;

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

					m_hit_pause = true;
					m_hit_pause_timer = 0.0f;

					m_camera_shake_timer = 0.15f;
					m_camera_shake_strength = 4.0f;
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

					m_hit_pause = true;
					m_hit_pause_timer = 0.0f;

					m_camera_shake_timer = 0.2f;
					m_camera_shake_strength = 7.0f;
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
				m_player_hit_flash = 0.5f;
            }
        }


        for (auto& e : m_enemy_zigzag)
        {
            if (e.m_alive && CheckCollisionRecs(playerRect, e.get_bounds()))
            {
                e.m_alive = false;
                m_lives--;
                PlaySound(m_player_hit);
				m_player_hit_flash = 0.5f;
            }
        }


		// enemy shooting
        constexpr float ALIGN_TOLERANCE = 12.0f;

        for (auto& e : m_enemy_straight)
        {
            if (!e.m_alive) continue;

            e.m_shoot_timer += dt;

            if (fabs(e.m_position.x - m_player.m_transform.m_position.x) < ALIGN_TOLERANCE
                && e.m_shoot_timer >= 1.0f)
            {
                e.m_shoot_timer = 0.0f;

                m_projectiles.emplace_back(m_enemy_projectile_tex, e.m_position);
                auto& p = m_projectiles.back();
                p.m_direction = { 0, 1 };
                p.m_rotation = 90.0f;
                p.m_owner = ProjectileOwner::Enemy;
            }
        }

        for (auto& e : m_enemy_zigzag)
        {
            if (!e.m_alive) continue;
            e.m_shoot_timer += dt;
            if (fabs(e.m_position.x - m_player.m_transform.m_position.x) < ALIGN_TOLERANCE
                && e.m_shoot_timer >= 1.0f)
            {
                e.m_shoot_timer = 0.0f;
                m_projectiles.emplace_back(m_enemy_projectile_tex, e.m_position);
                auto& p = m_projectiles.back();
                p.m_direction = { 0, 1 };
                p.m_rotation = 90.0f;
                p.m_owner = ProjectileOwner::Enemy;
            }
		}


        
		// enemy projectile - player collision
        for (auto& p : m_projectiles)
        {
            if (!p.m_alive || p.m_owner != ProjectileOwner::Enemy)
                continue;

            Rectangle pRect{
                p.m_position.x - 5,
                p.m_position.y - 5,
                10, 10
            };

            if (CheckCollisionRecs(pRect, playerRect))
            {
                p.m_alive = false;
                m_lives--;

                PlaySound(m_player_hit);
				m_player_hit_flash = 0.5f;

                if (m_lives <= 0)
                {
                    m_player_won = false;
                    m_state = GameState::GameOver;
                }
                else
                {
                    m_state = GameState::PlayerHit; //go to PlayerHit screen
                    m_hit_timer = 0.0f;             //start hit delay
                }

                break;
            }

        }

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

		// Player Hit Screen Logic
        if (m_state == GameState::PlayerHit)
        {
            m_hit_timer += dt;

            if (m_hit_timer >= 1.5f) // show hit screen for 1.5 seconds
            {
                m_state = GameState::Play;  // return to gameplay
            }

            return; // stop updating gameplay
        }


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

        // Draw Player Hit Screen
        if (m_state == GameState::PlayerHit)
        {
			ClearBackground(GRAY);

            DrawText("YOU WERE HIT!", 460, 300, 40, RED);
            DrawText("PRESS 'F' TO RESTART THE GAME", 520, 360, 24, BLUE);

            EndDrawing();
            return;
        }

        // Draw Game Over Screen
        if (m_state == GameState::GameOver)
        {
			ClearBackground(GRAY);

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

			EndDrawing();
			return;
        }

		// Begin 2D camera mode
        BeginMode2D(Camera2D{
            .offset = m_camera_shake_offset,
            .target = {0,0},
            .rotation = 0.0f,
            .zoom = 1.0f
            });

        // Draw background
        DrawTextureEx(
            m_background_tex,
            { 0,0 },
            0.0f,
            m_screen_size.x / m_background_tex.width, WHITE);

        // Draw player
        m_player.draw();

		// Player Hit Flash Effect
        if (m_player_hit_flash > 0.0f)
        {
            float t = m_player_hit_flash / 0.5f;

            t = t * t;

            Color flashColor = {
                255,
                (unsigned char)(255 * (1.0f - t)),
                (unsigned char)(255 * (1.0f - t)),
                255
            };

            m_player.m_sprite.set_tint(flashColor);
        }
        else
        {
            m_player.m_sprite.set_tint(WHITE);
        }

        // Draw projectiles
        for (auto& p : m_projectiles) p.draw();

        // Draw enemy
        for (auto& e : m_enemy_straight) e.draw();
        for (auto& e : m_enemy_zigzag) e.draw();

		EndMode2D();

		// Draw Text HUD
        DrawText(TextFormat("Score: %d", m_score), 20, 20, 20, WHITE);
        DrawText(TextFormat("Lives: %d", m_lives), 20, 45, 20, GREEN);
        DrawText(TextFormat("Score to Win: %d", SCORE_TO_WIN), 20, 70, 20, BLUE);


        EndDrawing();
    }
}
