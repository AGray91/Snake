#include "Application.h"
#include "Main_Menu.h"
#include "Game_Over_Menu.h"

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

	// Set up Main Menu UI...
	AGSnake2D::Main_Menu::init(m_window);
	AGSnake2D::Main_Menu::bind_play_btn_onclick(std::bind(&Application::start_game, this));

	// Set up Game Over UI...
	AGSnake2D::Game_Over_Menu::init(m_window);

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
				Main_Menu::handle_event(*event);
				break;

			case GAME:
				m_game->input(*event);
				break;

			case END_MENU:
				Game_Over_Menu::handle_event(*event);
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
		Main_Menu::update(m_window);
		break;

	case GAME:
		m_game->update(_fps);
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
		AGSnake2D::Main_Menu::render(m_window);
		break;

	case GAME:
		m_game->render(m_window);
		break;

	case END_MENU:
		AGSnake2D::Game_Over_Menu::render(m_window);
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
		Main_Menu::reset();
		m_state = EState::MAIN_MENU;
	}
}