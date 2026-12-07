#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Game.h"
#include "Main_Menu.h"
#include "Game_Over_Menu.h"
#include "UI_Game.h"

#define	SCREEN_WIDTH	1200
#define	SCREEN_HEIGHT	800
#define	TITLE			"SNAKE"
#define	FRAMERATE_LIMIT 60
#define	REFRESH_RATE	0.2f
#define	TILE_SIZE		32
#define	ROWS			21
#define	COLUMNS			21

namespace AGSnake2D
{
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
		Game_Over_Menu m_game_over_menu;
		UI_Game	m_ui_game;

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

		void on_game_paused();
		void on_apple_caught();
	};
}