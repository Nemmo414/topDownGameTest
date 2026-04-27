#include "ResourceManager.h"

//ResourceManager* ResourceManager::resMgrInstance = nullptr;

std::map<std::string, sf::Texture*> ResourceManager::textures;

ResourceManager::ResourceManager()
{}

/*
sf::Texture* ResourceManager::privGetTexture(std::string filename)
{

    for (int i = 0; i < textures.size(); i++)
    {
        if (textures[i].first == filename)
        {
            return textures[i].second;
        }
    }

    sf::Texture t1;
    t1.loadFromFile(filename);
    textures.push_back({ filename, t1 });
    return textures[textures.size() - 1].second;
}
*/

// NOVO

sf::Texture* ResourceManager::getTexture(const std::string filename)
{

    for (auto i : textures)
    {
        if (i.first == filename)
        {
            //td::cout << "Found texture at index " << i << ", total textures: " << textures.size() << "\n";
            std::cout << "Texture " << filename << " loaded, address: " << i.second << "\n";
            return i.second;
        }
    }

    sf::Texture* t1 = new sf::Texture();
    if (!t1->loadFromFile(filename))
    {
        std::cout << "\n\n\n LOAD FAILED \n\n\n";
    }
    textures[filename] = t1;
    
    std::cout << "Texture loaded: " << filename << " of location: " << t1 << ", num. of textures: " << textures.size() << "\n";
    return textures[filename];
}

void ResourceManager::drawAll(sf::RenderWindow* window)
{
    for (auto i : textures)
    {
        sf::Sprite* s = new sf::Sprite();
        s->setTexture(*i.second);
        s->setPosition({200, 200});
        window->draw(*s);
    }
}

int ResourceManager::getNumberOfTextures()
{
    return textures.size();
}
