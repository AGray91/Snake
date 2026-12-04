#pragma once
#include "SFML/Audio.hpp"
#include <string>

namespace AGSnake2D
{
	class Sound
	{
	public:
		void load(std::string path);
		void play();

	private:
		sf::SoundBuffer m_buffer;
		std::optional<sf::Sound> m_sound;
	};
}


