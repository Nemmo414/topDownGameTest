#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include "ResourceManager.h"
#include "Serialization.h"


class Sprite
{
public:
    sf::Vector2f posInSheet;
    float fps;
    sf::Vector2f myScale;
    sf::Time elapsedTime;
    sf::Sprite sprite;
    sf::Vector2f size;
    sf::Vector2u textureSize;
    sf::Texture* myT;
    std::string myFilename;
    std::string myName;
    bool fake3D = false;

    void updateSprite(sf::Time dt);
    void setSpritePos(sf::Vector2f pos);
    void setSpritePosInSheet(sf::Vector2f pos);
    sf::Vector2f getSize();
    sf::Vector2f getPosition();
    std::string spriteDataToString();
    Sprite(sf::Vector2f p, sf::Vector2f sp, float fr, std::string filename, std::string name, sf::Vector2f _size, sf::Vector2f scale, bool f3D);
    Sprite(std::string str);
    Sprite();
};

