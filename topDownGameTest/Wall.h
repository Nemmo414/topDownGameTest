#pragma once
#include "Hitbox.h"
#include "Serialization.h" 
#include <SFML/Graphics.hpp>

class Wall
{
public:
	Hitbox hitbox;
	sf::RectangleShape form;
	Wall(sf::Vector2f size, sf::Vector2f pos, sf::Color color);
	std::string wallInfoToString();
	Wall wallFromString(std::string str);
	Wall();
};

