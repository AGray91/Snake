#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include <functional>

namespace AGSnake2D
{
	inline constexpr unsigned int	MAX_STRING_LEN	= 32;
	inline constexpr char			FONT[]			= "..\\..\\..\\Assets\\Fonts\\KOMIKAP_.ttf";
	inline constexpr sf::Color		FONT_COLOUR		= sf::Color::White;
	inline constexpr char			TITLE[]			= "Snake 2D";
	inline constexpr unsigned int	TITLE_CHARSIZE	= 75;
	inline constexpr char			PLAY[]			= "Play";
	inline constexpr unsigned int	PLAY_CHARSIZE	= 45;
	inline constexpr sf::Color		PLAY_HIGHLIGHT	= sf::Color(211, 211, 211, 255);
	inline constexpr unsigned int	PLAY_BTN_WIDTH	= 160;
	inline constexpr unsigned int	PLAY_BTN_HEIGHT = 80;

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
	};	
}