#include "UI_Game.h"
#include <iostream>

void AGSnake2D::UI_Game::init(sf::RenderWindow& window)
{
	assert(m_font.openFromFile(FONT));

	// Set up pause button...
	m_pause_btn.setFillColor(sf::Color::Black);
	m_pause_btn.setOutlineColor(sf::Color::White);
	m_pause_btn.setOutlineThickness(2);
	m_pause_btn.setSize(sf::Vector2f(PAUSE_BTN_WIDTH, PAUSE_BTN_HEIGHT));
	m_pause_btn.setPosition(sf::Vector2f(5, (window.getSize().y - PAUSE_BTN_HEIGHT) - 5));

	m_is_visible = true;
	m_score = 0;
	m_pause_btn_clicked = false;
}

void AGSnake2D::UI_Game::handle_event(const sf::Event& event)
{
	if (event.getIf<sf::Event::MouseButtonPressed>())
	{
		m_mouse_btn_down = true;
		std::cout << "Mouse button down..." << std::endl;

	}
	else if (event.getIf<sf::Event::MouseButtonReleased>())
	{
		m_mouse_btn_down = false;
		m_pause_btn_clicked = false;
		std::cout << "Mouse button up..." << std::endl;
	}
}

void AGSnake2D::UI_Game::update(sf::RenderWindow& window)
{
	sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);
	sf::Vector2f mouse_pos_2f = sf::Vector2f(static_cast<float>(mouse_pos.x), static_cast<float>(mouse_pos.y));

	if (m_pause_btn.getGlobalBounds().contains(mouse_pos_2f))
	{
		m_pause_btn_mouse_hover = true;

		if (m_mouse_btn_down && !m_pause_btn_clicked)
		{
			std::cout << "Pause button clicked!" << std::endl;
			m_pause_btn_clicked = true;

			if (m_is_paused)
				m_is_paused = false;
			else
				m_is_paused = true;

			if (m_delegate)
				m_delegate();
		}
	}
	else
	{
		m_pause_btn_mouse_hover = false;
	}
}

void AGSnake2D::UI_Game::render(sf::RenderWindow& window, sf::Vector2f game_pos, sf::Vector2f game_size)
{
	// Render pause button...
	if (m_pause_btn_mouse_hover)
		m_pause_btn.setFillColor(sf::Color::White);
	else
		m_pause_btn.setFillColor(sf::Color::Black);

	m_pause_btn.setPosition(sf::Vector2f(game_pos.x, (game_pos.y + game_size.y + m_pause_btn.getOutlineThickness())));
	window.draw(m_pause_btn);

	sf::Text m_pause_btn_text(m_font);

	if (m_is_paused)
		m_pause_btn_text.setString("||");
	else
		m_pause_btn_text.setString(">");

	m_pause_btn_text.setCharacterSize(34);
	m_pause_btn_text.setFillColor(sf::Color::White);
	sf::Vector2f text_bounds = m_pause_btn_text.getGlobalBounds().size;
	m_pause_btn_text.setPosition(sf::Vector2f(m_pause_btn.getPosition().x + 20, m_pause_btn.getPosition().y + 5));
	window.draw(m_pause_btn_text);

	// Render score...
	sf::Text m_score_text(m_font);
	m_score_text.setCharacterSize(32);
	m_score_text.setFillColor(sf::Color::White);
	std::string score_text = std::to_string(m_score);
	std::string final_score_text = std::to_string(440);
	m_score_text.setString(score_text + "/" + final_score_text);
	sf::Vector2f text_size = m_score_text.getGlobalBounds().size;
	m_score_text.setPosition(sf::Vector2f((game_pos.x + game_size.x) - text_size.x, game_pos.y + game_size.y));
	
	window.draw(m_score_text);
}

void AGSnake2D::UI_Game::set_score(unsigned int score)
{
	m_score = score;
}

void AGSnake2D::UI_Game::bind_to_event_pause(std::function<void()> delegate)
{
	m_delegate = delegate;
}
