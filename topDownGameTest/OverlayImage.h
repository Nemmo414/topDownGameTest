#pragma once
#include <SFML/Graphics.hpp>
#include "ResourceManager.h"
#include "Sprite.h"

class OverlayImage
{
public:
	OverlayImage(sf::Vector2f size, sf::Color color, std::string textureFile, bool sprite, bool shape, int _fps, float scale);

	Sprite sprite;
	//sf::Sprite sprite;
	sf::Texture* texture = nullptr;
	sf::RectangleShape shape;

	bool hasSprite;
	bool hasShape;
};

