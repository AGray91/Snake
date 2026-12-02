#pragma once
#include <SFML/Graphics.hpp>

namespace AGSnake2D
{
	class Sprite
	{
	public:
		Sprite(unsigned int tile_size);

		virtual void render(sf::RenderWindow& window);

		void set_position(sf::Vector2u new_pos);
		void set_colour(sf::Color color);
		sf::Vector2u get_position();
		sf::Vector2u get_size();


	protected:
		unsigned int m_tile_size;
		sf::RectangleShape m_shape;
		sf::Vector2u m_position;
	};
}