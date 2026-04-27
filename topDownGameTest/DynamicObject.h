#pragma once
#include "Interactable.h"
#include "Wall.h"
#include "Sprite.h"
#include "Line.h"

class DynamicObject
{
public:
	
	//Interactable i;
	//Wall w;
	Sprite sprite;
	std::string scriptFname;
	std::string updateFname;
	std::string spriteFname;
	Wall wall;
	Hitbox interHitbox;
	sf::Vector2f position;
	sf::Vector2f wallOffset;

	int interactionScriptIndex = -1;
	int updateScriptIndex = -1;

	//sf::Texture texture;
	//Sprite* s = nullptr;
	bool hasSprite = false;
	bool wallVisible = false;
	bool solid = false;

	DynamicObject(sf::Vector2f pos, sf::Vector2f wallSize, sf::Vector2f wallOffset, sf::Vector2f interSize, 
		std::string scriptFile, std::string updateFile, bool isSolid, std::string spriteFile, 
		sf::Vector2f spriteSheetPos, sf::Vector2f spriteWorldSize, float spriteScale, int spriteFps, bool fake3d);

	DynamicObject(sf::Vector2f pos, sf::Vector2f wallSize, sf::Vector2f wallOffset, sf::Vector2f interSize,
		std::string scriptFile, std::string updateFile, bool isSolid, std::string spriteString);

	DynamicObject(sf::Vector2f pos, sf::Vector2f wallSize, sf::Vector2f wallOffset, sf::Vector2f interSize,
		std::string scriptFile, std::string updateFile, bool isSolid);

	DynamicObject(std::string str);

	DynamicObject();
	std::string dynamicObjectToString();
	void update(sf::Time dt);
};

