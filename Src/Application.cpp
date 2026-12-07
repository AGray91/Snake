#include "Application.h"
#include "Game_Over_Menu.h"
#include <iostream>

void AGSnake2D::Application::run()
{
	// Create Window...
	m_window.create(sf::VideoMode(sf::Vector2u(SCREEN_WIDTH, SCREEN_HEIGHT)), TITLE, sf::Style::Default);
	m_window.setFramerateLimit(FRAMERATE_LIMIT);

	// Set up game layout and initialise game...
	m_game = std::make_unique<AGSnake2D::Game>(TILE_SIZE, ROWS, COLUMNS, REFRESH_RATE);
	sf::Vector2f game_pos = sf::Vector2f((SCREEN_WIDTH - ROWS * TILE_SIZE) / 2, (SCREEN_HEIGHT - COLUMNS * TILE_SIZE) / 2);
	m_game->set_position(game_pos);
	m_game->bind_game_over(std::bind(&Application::end_game, this));
	m_game->bind_apple_caught(std::bind(&Application::on_apple_caught, this));

	// Set up Main Menu UI...
	m_main_menu.init(m_window);
	m_main_menu.bind_play_btn_onclick(std::bind(&Application::start_game, this));

	// Set up Game Over UI...
	m_game_over_menu.init(m_window);

	// Set up in game UI...
	m_ui_game.init(m_window);
	m_ui_game.bind_to_event_pause(std::bind(&Application::on_game_paused, this));

	// Set initial state...
	m_state = AGSnake2D::EState::MAIN_MENU;

	// Set up time management...
	m_timer_active = false;
	m_timer_time = 0;
	m_timer_target = 5.0f;


	// Main loop...
	while (m_window.isOpen())
	{
		m_dt = m_clock.restart();
		m_fps = m_dt.asSeconds();

		if (m_timer_active)
			update_timer(m_fps);

		input();
		update(m_fps);
		render();
	}
}


void AGSnake2D::Application::input()
{
	while (std::optional event = m_window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_window.close();
		}
		else
		{
			switch (m_state)
			{
			case MAIN_MENU:
				m_main_menu.handle_event(*event);
				break;

			case GAME:
				m_game->input(*event);
				m_ui_game.handle_event(*event);
				break;

			case END_MENU:
				m_game_over_menu.handle_event(*event);
				break;
			}
		}
	}
}

void AGSnake2D::Application::update(float _fps)
{
	switch (m_state)
	{
	case MAIN_MENU:
		m_main_menu.update(m_window);
		break;

	case GAME:
		m_game->update(_fps);
		m_ui_game.update(m_window);
		break;

	case END_MENU:
		break;
	}
}

void AGSnake2D::Application::render()
{
	m_window.clear();


	switch (m_state)
	{
	case MAIN_MENU:
		m_main_menu.render(m_window);
		break;

	case GAME:
		m_game->render(m_window);
		m_ui_game.render(m_window, m_game->get_position(), m_game->get_size());
		break;

	case END_MENU:
		m_game_over_menu.render(m_window);
		break;
	}

	m_window.display();
}

void AGSnake2D::Application::start_game()
{
	m_state = EState::GAME;
	m_game->restart();
}

void AGSnake2D::Application::end_game()
{
	m_state = EState::END_MENU;
	start_timer();
}

void AGSnake2D::Application::start_timer()
{
	m_timer_active = true;
	m_timer_time = 0.0;
}

void AGSnake2D::Application::update_timer(float elapsed)
{
	m_timer_time += elapsed;

	if (m_timer_time > m_timer_target)
	{
		m_timer_time = 0.0f;
		m_timer_active = false;
		m_main_menu.reset();
		m_state = EState::MAIN_MENU;
	}
}

void AGSnake2D::Application::on_game_paused()
{

	bool is_playing = m_game->get_is_playing();

	if (is_playing)
	{
		m_game->set_is_playing(false);
		std::cout << "Game Paused..." << std::endl;
 	}
	else
	{
		m_game->set_is_playing(true);
		std::cout << "Game Unpaused..." << std::endl;
	}
}

void AGSnake2D::Application::on_apple_caught()
{
	unsigned int apples_caught = m_game->get_apples_caught();
	m_ui_game.set_score(apples_caught);
}