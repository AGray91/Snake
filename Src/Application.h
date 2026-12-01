#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Game.h"
#include "Main_Menu.h"

namespace AGSnake2D
{
	inline constexpr unsigned int	SCREEN_WIDTH	= 1200;
	inline constexpr unsigned int	SCREEN_HEIGHT	= 800;
	inline constexpr char			TITLE[]			= "SNAKE";
	inline constexpr unsigned int	FRAMERATE_LIMIT = 60;
	inline constexpr float			REFRESH_RATE	= 0.2f;
	inline constexpr unsigned int	TILE_SIZE		= 32;
	inline constexpr unsigned int	ROWS			= 21;
	inline constexpr unsigned int	COLUMNS			= 21;

	enum EState
	{
		MAIN_MENU,
		GAME,
		END_MENU
	};

	class Application
	{
	public:
		void run();

	private:
		sf::RenderWindow m_window;
		sf::Clock m_clock;
		sf::Time m_dt;

		// UI
		Main_Menu m_main_menu;

		float m_fps;
		EState m_state;

		bool m_timer_active;
		float m_timer_time;
		float m_timer_target;

		std::unique_ptr<Game> m_game;

		void input();
		void update(float _dt);
		void render();

		void start_game();
		void end_game();

		void start_timer();
		void update_timer(float elasped);
	};
}