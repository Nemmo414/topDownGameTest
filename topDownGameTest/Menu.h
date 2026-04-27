#pragma once
#include "MenuItem.h"
#include <SFML/Graphics.hpp>

class Menu
{
public:
	std::vector<MenuItem> options;
	std::vector<sf::Text> optionTexts;
	sf::RectangleShape box;
	sf::RectangleShape cursor;

	sf::Font font;

	int optionIndex = 0;
	sf::Vector2f boxSize;
	sf::Vector2f boxPos;
	float optionHeight = 31.f;

	Menu();
	Menu(std::string menuFile);
	void setStrings();

	void updateCursor();
	void drawAll(sf::RenderWindow* window);
};

