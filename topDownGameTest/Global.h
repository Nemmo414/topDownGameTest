#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include "ResourceManager.h"

class Global
{
private:
	/*
	static Global* global;
	Global();
	~Global();

	static Global& Instance()
	{
		if (!global)
		{
			global = new Global();
		}
		return *global;
	}
	*/
	//ResourceManager resourceManager;

public:
	sf::Vector2f windowSize;


	bool textboxNeedsClosing = false;
	bool menuNeedsClosing = false;
	bool allMenusNeedClosing = false;

	//ResourceManager* resMgr = &resourceManager;
	std::vector<std::pair<std::string, sf::Texture>> textures = {};

	sf::Vector2f playerMove = {0.f,0.f};
	sf::Time textboxWaitTime = sf::seconds(0);
	std::vector<std::pair<std::string, std::string>> values;
	void addValue(std::string name, std::string value);
	void setValue(std::string name, std::string value);
	void deleteValue(std::string name);
	void listAllValues();
	std::string getValue(std::string name);
};

