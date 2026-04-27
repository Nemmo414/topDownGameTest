#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include "ECS.h"
#include "AdditionalFunctions.h"
#include "Consts.h"

class AssetManager
{
private:

	AssetManager();
	~AssetManager();

	static std::vector<std::pair<std::string, Sprite>> loadedSprites;

	static void spriteToFile(std::string filename, std::string identifier);
	static Sprite spriteFromFile(std::string filename, std::string identifier);
	static int findSpriteIndex(std::string identifier);

public:

	static bool checkSpriteLoaded(std::string idenitifier);
	static bool loadSprite(std::string identifier, std::string file);

};

