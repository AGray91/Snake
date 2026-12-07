#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include "Player.h"
#include "Random_Gen.h"
#include "Sound.h"
#include "UI_Game.h"

// INPUT MAP
#define K_ESCAPE		sf::Keyboard::Key::Escape
#define K_UP			sf::Keyboard::Key::W
#define K_DOWN			sf::Keyboard::Key::S
#define K_LEFT			sf::Keyboard::Key::A
#define K_RIGHT			sf::Keyboard::Key::D

#define MAX_APPLES		4

#define EAT_SOUND		"..\\..\\..\\Assets\\Sounds\\back_004.ogg"

namespace AGSnake2D
{
	class Game
	{
	public:
		Game(unsigned int tile_size, unsigned int rows, unsigned int columns, float refresh_rate);

		void input(const sf::Event& event);
		void update(float dt);
		void render(sf::RenderWindow& window);
		void restart();
		void set_is_playing(bool val);
		bool get_is_playing();
		void set_is_visible(bool val);
		void set_position(sf::Vector2f new_pos);
		sf::Vector2f get_position();
		sf::Vector2f get_size();
		unsigned int get_apples_caught();

		void bind_game_over(std::function<void()> call_back);
		void bind_apple_caught(std::function<void()> call_back);

	private:
		// Properties...
		bool m_is_playing;
		bool m_is_visible;
		bool m_is_first_pass;
		bool m_controls_locked;
		float m_refresh_rate;
		float m_time_elapsed;

		unsigned int m_tile_size;
		unsigned int m_rows;
		unsigned int m_columns;
		sf::Vector2f m_position;

		// UI...
		// UI_Game m_ui_game;

		bool m_apple_caught;
		unsigned int m_apples_caught;

		DIRECTION m_direction;

		sf::RectangleShape m_background;

		std::function<void()> m_delegate_game_over;
		std::function<void()> m_delegate_apple_caught;

		std::unique_ptr<Random_Gen> m_random_gen;

		std::unique_ptr<Player> m_player;
		std::unique_ptr<Sprite> m_apple;

		// Sound...
		Sound m_eat_sound;

		// Methods...
		void check_bounds();
		void set_player_direction(DIRECTION _direction);
		bool is_apple_caught();
		void next_apple();
		void end_game();
	};
}