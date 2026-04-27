#pragma once
#include "Hitbox.h"
#include "Serialization.h"
#include "Sprite.h"
#include "ResourceManager.h"

class Interactable
{
public:
	//sf::Texture texture;
	Sprite sprite;
	Hitbox hitbox;
	sf::RectangleShape form;
	std::vector<std::string> myText;
	std::string myfname;
	int scriptIndex = -1;

	Interactable();
	//Interactable(sf::Vector2f myPos, sf::Vector2f mySize, sf::Color myColor, std::vector<std::string> text);
	Interactable(sf::Vector2f myPos, sf::Vector2f mySize, sf::Color myColor, std::string fname, 
		std::string spriteFname, sf::Vector2f spritePos, sf::Vector2f spriteSize, sf::Vector2f spriteSheetPos, 
		sf::Vector2f spriteScale, int spriteFps, bool is3D);
	Interactable(sf::Vector2f myPos, sf::Vector2f mySize, sf::Color myColor, std::string fname,
		std::string spriteString);
	Interactable(std::string str);
	void setSprite(std::string fname, int fps, sf::Vector2f pos, sf::Vector2f sheetPos, sf::Vector2f size);
	std::string interactableInfoToString();
	Interactable interactableFromString(std::string str);
};

