#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
//#include "Wall.h"
//#include "Interactable.h"
//#include "DynamicObject.h"
#include "AdditionalFunctions.h"
#include "ECS.h"

class Room
{
public:
	std::string name = "testRoom";
	sf::Vector2f m_size = {600, 520}; // TODO: implementirati velicinu
	Sprite errorSprite; //TODO: namestiti
	//std::vector<Interactable> interactables;
	//std::vector<Wall> walls;
	//std::vector<DynamicObject> dynamicObjects;

	registry m_registry;
	entity m_entityCount = 0;
	entity room_createEntity();

	void saveToFile(std::string file, registry& reg);
	std::string entityDataToString(entity e, registry& reg);
	void loadFromFile(std::string file);
	void entityFromString(std::string str);
	void clear();
};

