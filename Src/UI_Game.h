#pragma once
#include "SFML/Graphics.hpp"
#include <functional>

#define	MAX_STRING_LEN		32
#define	FONT				"..\\..\\..\\Assets\\Fonts\\Kenney Future.ttf"
#define	FONT_COLOUR			sf::Color::White
#define	PAUSE_HIGHLIGHT		sf::Color(211, 211, 211, 255)
#define	PAUSE_BTN_WIDTH		60
#define	PAUSE_BTN_HEIGHT	60


namespace AGSnake2D
{
	class UI_Game
	{
	public:

		void init(sf::RenderWindow& window);
		void handle_event(const sf::Event& event);
		void update(sf::RenderWindow& window);
		void render(sf::RenderWindow& window, sf::Vector2f game_pos, sf::Vector2f game_size);

		void set_score(unsigned int score);
		void bind_to_event_pause(std::function<void()> delegate);

		void set_is_visible(bool is_visible);

	private:
		bool m_is_visible;
		bool m_is_paused;
		unsigned int m_score;
		bool m_mouse_btn_down;
		bool m_pause_btn_mouse_hover;
		bool m_pause_btn_clicked;

		sf::Font m_font;

		sf::RectangleShape m_pause_btn;

		std::function<void()> m_delegate;
	};
}