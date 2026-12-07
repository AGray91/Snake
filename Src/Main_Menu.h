#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include <functional>

#define	MAX_STRING_LEN	32
#define	FONT			"..\\..\\..\\Assets\\Fonts\\Kenney Future.ttf"
#define	FONT_COLOUR		sf::Color::White
#define	TITLE			"Snake 2D"
#define	TITLE_CHARSIZE	75
#define	PLAY			"Play"
#define	PLAY_CHARSIZE	45
#define	PLAY_HIGHLIGHT	sf::Color(211, 211, 211, 255)
#define	PLAY_BTN_WIDTH	160
#define	PLAY_BTN_HEIGHT 80

namespace AGSnake2D
{
	class Main_Menu
	{
	public:
		void init(sf::RenderWindow& window);
		void handle_event(const sf::Event& event);
		void render(sf::RenderWindow& window);
		void update(sf::RenderWindow& window);
		void reset();

		void bind_play_btn_onclick(std::function<void()> delegate);

		void set_is_visible(bool val);
		bool get_is_visible();

	private:
		sf::Font m_font;

		sf::RectangleShape m_play_btn;

		bool m_is_visible = false;
		bool m_play_btn_mouse_hover = false;
		bool m_mouse_btn_down = false;

		std::function<void()> m_delegate_play_btn_onclick;

		void render_title(sf::RenderWindow& window);
		void render_play(sf::RenderWindow& window);
	};	
}