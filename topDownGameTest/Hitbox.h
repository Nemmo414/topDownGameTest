#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Hitbox
{
public:
	sf::RectangleShape box;
	//std::string type;

	enum Type
	{
		Wall,
		Event
	};
	int type = Type::Wall;

	Hitbox(int _type); //code: type = s;
	Hitbox();
	sf::Vector2f getPosition();
	sf::Vector2f getCenter();
};

