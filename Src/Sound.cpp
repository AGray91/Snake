#include "Sound.h"
#include <iostream>

void AGSnake2D::Sound::load(std::string path)
{
	if (m_buffer.loadFromFile(path))
	{
		m_sound.emplace(m_buffer);
	}
	else
	{
		// Log error...
		std::cout << "Eat sound file did not load!" << std::endl;
	}
}

void AGSnake2D::Sound::play()
{
	if (m_sound)
	{
		m_sound->play();
	}
}
