#include "Sprite.h"

AGSnake2D::Sprite::Sprite(unsigned int tile_size)
{
	m_tile_size = tile_size;
	m_shape.setSize(sf::Vector2f(tile_size, tile_size));
}

void AGSnake2D::Sprite::set_position(sf::Vector2u new_pos)
{
	m_position = new_pos;
}

void AGSnake2D::Sprite::set_colour(sf::Color color)
{
	m_shape.setFillColor(color);
}

sf::Vector2u AGSnake2D::Sprite::get_position()
{
	return m_position;
}

sf::Vector2u AGSnake2D::Sprite::get_size()
{
	return (sf::Vector2u)m_shape.getSize();
}

void AGSnake2D::Sprite::render(sf::RenderWindow& window)
{
	sf::Vector2f new_pos(m_position);
	m_shape.setPosition(new_pos);
	window.draw(m_shape);
}