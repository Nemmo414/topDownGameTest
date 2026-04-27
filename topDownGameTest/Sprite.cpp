#include "Sprite.h"

Sprite::Sprite(sf::Vector2f p, sf::Vector2f sp, float fr, std::string filename, std::string name, sf::Vector2f _size, sf::Vector2f scale, bool f3D)
{
    sprite.setPosition(p);
    posInSheet = sp;
    fps = fr;
    myT = ResourceManager::getTexture(filename);
    myFilename = filename;
    myName = name;
    size = _size;
    myScale = scale;
    sprite.setScale(scale);
    fake3D = f3D;
    textureSize = myT->getSize();
    std::cout << "Size of texture " << filename << " : " << textureSize.x << "/" << textureSize.y << "\n";
    sprite.setTexture(*myT);
    sprite.setTextureRect(sf::IntRect(posInSheet.x * size.x, posInSheet.y * size.y, size.x, size.y));
}

Sprite::Sprite(std::string str)
{
    std::cout << "Loading sprite from string: " << str << "\n";
    /*
    std::vector<std::string> params = splitStringToArgs(str);
    sprite.setPosition({std::stof(params[0]), std::stof(params[1])});
    posInSheet = {std::stof(params[2]), std::stof(params[3])};
    fps = std::stof(params[4]);
    myT = ResourceManager::getTexture(params[5]);
    size = { std::stof(params[6]), std::stof(params[7]) };
    textureSize = myT->getSize();
    sprite.setScale(std::stof(params[8]), std::stof(params[9]));
    fake3D = std::stoi(params[10]);

    std::cout << "Size of texture " << params[5] << " : " << textureSize.x << "/" << textureSize.y << "\n";
    sprite.setTexture(*myT);
    sprite.setTextureRect(sf::IntRect(posInSheet.x * size.x, posInSheet.y * size.y, size.x, size.y));
    */


    //bolji red
    std::vector<std::string> args = splitStringToArgs(str);
    myFilename = args[0];
    myT = ResourceManager::getTexture(args[0]);
    sprite.setPosition({ std::stof(args[1]), std::stof(args[2]) });
    size = { std::stof(args[3]), std::stof(args[4]) };
    posInSheet = { std::stof(args[5]), std::stof(args[6]) };
    sprite.setScale(std::stof(args[7]), std::stof(args[8]));
    fps = std::stof(args[9]);
    fake3D = std::stoi(args[10]);
    myName = args[11];

    std::cout << "Size of texture " << args[5] << " : " << textureSize.x << "/" << textureSize.y << "\n";
    sprite.setTexture(*myT);
    sprite.setTextureRect(sf::IntRect(posInSheet.x * size.x, posInSheet.y * size.y, size.x, size.y));

    //std::cout << "Created sprite at: " << sprite.getPosition().x << " / " << sprite.getPosition().y << "\n";
}

Sprite::Sprite()
{
    fps = 0;
    myT = nullptr;
}

void Sprite::setSpritePosInSheet(sf::Vector2f pos)
{
    posInSheet = pos;
}

sf::Vector2f Sprite::getSize()
{
    return sprite.getGlobalBounds().getSize();
}

sf::Vector2f Sprite::getPosition()
{
    return sprite.getPosition();
}

std::string Sprite::spriteDataToString()
{
    std::string data = "";
    data += myFilename + ",";
    data += std::to_string(sprite.getPosition().x) + "," + std::to_string(sprite.getPosition().y) + ",";
    data += std::to_string(size.x) + "," + std::to_string(size.y) + ",";
    data += std::to_string(posInSheet.x) + "," + std::to_string(posInSheet.y) + ",";
    data += std::to_string(sprite.getScale().x) + "," + std::to_string(sprite.getScale().y) + ",";
    data += std::to_string(fps) + ",";
    data += std::to_string(fake3D) + ",";
    data += myName + ",";
    return data;
}

void Sprite::updateSprite(sf::Time dt)
{
    //std::cout << "Sprite updated :D\n";
    elapsedTime += dt;
    //std::cout << elapsedTime.asSeconds() << " / " << (1.0f / fps) << "\n";
    if (fps != 0.f and elapsedTime.asSeconds() >= (1.0f / fps))
    {
        elapsedTime = sf::seconds(0);
        posInSheet.x += 1 * ((posInSheet.x + 1) * size.x <= textureSize.x);
        posInSheet.x *= ((posInSheet.x + 1) * size.x <= textureSize.x);

        //std::cout << "pos * size: " << (posInSheet.x + 1) * size.x << ", texture size: " << textureSize.x << "\n";
        sprite.setTextureRect(sf::IntRect(posInSheet.x * size.x, posInSheet.y * size.y, size.x, size.y));
    }
}
void Sprite::setSpritePos(sf::Vector2f pos)
{
    sprite.setPosition(pos);
}
