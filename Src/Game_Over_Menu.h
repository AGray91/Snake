#pragma once
#include <string>
#include <SFML/Graphics.hpp>

#define FONT				"..\\..\\..\\Assets\\Fonts\\Kenney Future.ttf"
#define FONT_COLOUR			sf::Color::White
#define GAME_OVER_MESSAGE	"GAME OVER"
#define TITLE_CHARSIZE		75
#define BACKGROUND_COLOUR	sf::Color::Black

namespace AGSnake2D
{
	class Game_Over_Menu
	{
	public:
		void init(sf::RenderWindow& window);
		void handle_event(const sf::Event& event);
		void render(sf::RenderWindow& window);

		void set_is_visible(bool val);
		bool get_is_visible();

	private:
		bool m_is_visible;
		sf::Font m_font;
		sf::RectangleShape m_background;
	};
}