#include "Player.h"
#include <cmath>

AGSnake2D::Player::Player(unsigned int tile_size, unsigned int rows, unsigned int columns) : Sprite(tile_size)
{
	m_tail_coords.reserve(rows * columns);
	set_colour(head_colour);
}

void AGSnake2D::Player::update_tail()
{
	if (m_tail_coords.size() < 1)
		return;

	for (size_t i = m_tail_coords.size() - 1; i > 0; i--)
	{
		m_tail_coords[i] = m_tail_coords[i - 1];
	}

	m_tail_coords[0] = m_position;
}

void AGSnake2D::Player::render(sf::RenderWindow& window)
{
	sf::Vector2f new_pos(m_position);
	m_shape.setPosition(new_pos);
	window.draw(m_shape);

	if (m_tail_coords.size() < 1)
		return;

	for (size_t i = 0; i < m_tail_coords.size(); i++)
	{
		sf::RectangleShape tail_shape(m_shape.getSize());
		new_pos = sf::Vector2f(m_tail_coords[i]);
		tail_shape.setPosition(new_pos);
		tail_shape.setFillColor(tail_colour);
		window.draw(tail_shape);
	}
}

void AGSnake2D::Player::add_tail(DIRECTION direction)
{
	sf::Vector2u last_coords;

	if (m_tail_coords.size() > 1)
		last_coords = m_tail_coords[m_tail_coords.size() - 1];
	else
		last_coords = m_position;

	sf::Vector2u new_tail_coords;

	switch (direction)
	{
	case DIRECTION::LEFT:
		new_tail_coords = sf::Vector2u(last_coords.x + m_tile_size, last_coords.y);
		break;

	case DIRECTION::RIGHT:
		new_tail_coords = sf::Vector2u(last_coords.x - m_tile_size, last_coords.y);
		break;

	case DIRECTION::UP:
		new_tail_coords = sf::Vector2u(last_coords.x, last_coords.y + m_tile_size);
		break;

	case DIRECTION::DOWN:
		new_tail_coords = sf::Vector2u(last_coords.x, last_coords.y - m_tile_size);
		break;
	}

	m_tail_coords.push_back(new_tail_coords);
}

bool AGSnake2D::Player::check_tail_collision()
{
	bool retval = false;

	sf::Vector2u p_pos = get_position();
	sf::Vector2u p_size = p_pos + get_size();

	if (m_tail_coords.size() > 3)
	{
		for (size_t i = 3; i < m_tail_coords.size(); i++)
		{
			sf::Vector2u t_pos = m_tail_coords[i];
			sf::Vector2u t_size = t_pos + get_size();

			if (p_pos.x == t_pos.x && p_pos.y == t_pos.y)
			{
				retval = true;
				break;
			}
		}
	}

	return retval;
}

bool AGSnake2D::Player::check_tail_collision(sf::Vector2u pos)
{
	bool retval = false;

	if (m_tail_coords.size() > 0)
	{
		for (size_t i = 0; i < m_tail_coords.size(); ++i)
		{
			if (m_tail_coords[i].x == pos.x && m_tail_coords[i].y == pos.y)
			{
				retval = true;
				break;
			}
		}
	}

	return retval;
}
