#include "AssetManager.h"

std::vector<std::pair<std::string, Sprite>> AssetManager::loadedSprites;

void AssetManager::spriteToFile(std::string filename, std::string identifier)
{
    std::string filename_real = filename;
    if (getExtension(filename_real) != SPRITE_FILE_EXTENSION)
    {
        std::cout << "Whoopsie! Looks like you didn't include the extension in the filename! Don't worry though, it will be added automatically.\n";
        filename_real += SPRITE_FILE_EXTENSION;
    }
    if (checkSpriteLoaded(identifier) == false)
    {
        std::cout << "Sadly, no sprite associated with that identifier exists.\n";
        return;
    }
    std::ofstream file(filename_real);
    file << loadedSprites.at(findSpriteIndex(identifier)).second.spriteDataToString();
    std::cout << "Saved sprite to the following file: " << filename_real << " .\n";
}

Sprite AssetManager::spriteFromFile(std::string filename, std::string identifier)
{
    Sprite result;
    std::string filename_real = filename;
    if (getExtension(filename) != SPRITE_FILE_EXTENSION)
    {
        std::cout << "Oops! Wrong extension!\n";
        filename_real += SPRITE_FILE_EXTENSION;
    }
    std::ifstream file(filename_real);
    std::string str;
    std::vector<std::string> content;
    while (std::getline(file, str))
    {
        content.push_back(str);
    }
    if (content.size() > 1)
    {
        std::cout << "Hmm, there seems to be excessive data at the file " << filename_real << "\n";
    }
    result = Sprite(content.at(0));
    return result;
}

int AssetManager::findSpriteIndex(std::string identifier)
{
    for (int i = 0; i < loadedSprites.size(); i++)
    {
        if (loadedSprites.at(i).first == identifier) { return i; }
    }
    return -1;
}

bool AssetManager::checkSpriteLoaded(std::string idenitifier)
{
    bool result = 0;
    for (int i = 0; i < loadedSprites.size(); i++)
    {
        result += (loadedSprites.at(i).first == idenitifier);
    }
    return result;
}

bool AssetManager::loadSprite(std::string identifier, std::string file)
{
    if (checkSpriteLoaded(identifier))
    {
        return false;
    }
    loadedSprites.push_back({identifier, spriteFromFile(file,identifier)});
}

