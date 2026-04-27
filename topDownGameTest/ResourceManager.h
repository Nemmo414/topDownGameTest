#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <unordered_map>

class ResourceManager
{
private:
	ResourceManager();
	~ResourceManager();

	sf::Texture& privGetTexture(std::string filename);

	//static ResourceManager* resMgrInstance;

	//static ResourceManager& instance()
	//{
		//if (!resMgrInstance)
		//{resMgrInstance = new ResourceManager;}
		//return *resMgrInstance;
	//}

	static std::map<std::string, sf::Texture*> textures;
	//static ResourceManager* instance;

public:
	//static sf::Texture& getTexture(std::string filename);
	static sf::Texture* getTexture(const std::string filename);

	static void drawAll(sf::RenderWindow* window);

	static int getNumberOfTextures();

};