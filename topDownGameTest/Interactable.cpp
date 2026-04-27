#include "Interactable.h"

Interactable::Interactable()
{
	
}

//Interactable::Interactable(sf::Vector2f myPos, sf::Vector2f mySize, sf::Color myColor, std::vector<std::string> text)
Interactable::Interactable(sf::Vector2f myPos, sf::Vector2f mySize, sf::Color myColor, 
	std::string fname, std::string spriteFname, sf::Vector2f spritePos, sf::Vector2f spriteSize, 
	sf::Vector2f spriteSheetPos, sf::Vector2f spriteScale, int spriteFps, bool is3D)
{
	form.setSize(mySize);
	//form.setOrigin(form.getSize().x / 2, form.getSize().y / 2);
	form.setPosition(myPos);
	std::cout << "Interactable position set to " << form.getPosition().x << " / " << form.getPosition().y << "\n";
	form.setFillColor(sf::Color::Transparent);
	form.setOutlineThickness(2.5f);
	form.setOutlineColor(sf::Color::Red);

	//std::cout << "Form origin: " << form.getOrigin().x << ", " << form.getOrigin().y << "\n";
	//std::cout << "Form position: " << form.getPosition().x << ", " << form.getPosition().y << "\n";

	hitbox.box.setSize(form.getSize());
	//hitbox.box.setOrigin(hitbox.box.getSize().x / 2, hitbox.box.getSize().y / 2);
	hitbox.box.setPosition(form.getPosition());

	//texture = *ResourceManager::getTexture(spriteFname);

	myfname = fname;
	//texture.loadFromFile(spriteFname);

	//sprite = Sprite(spritePos, spriteSheetPos, spriteFps, texture, spriteSize);
	sprite = Sprite(form.getPosition(), spriteSheetPos, spriteFps, spriteFname, "sprite_name_here", spriteSize, {1,1}, is3D); //TODO: popraviti scale
	sprite.sprite.setScale(spriteScale);
	//sprite.sprite.setOrigin(sprite.getSize().x * spriteScale / 2, sprite.getSize().y * spriteScale / 2);
	sprite.setSpritePos(form.getPosition());
}

Interactable::Interactable(sf::Vector2f myPos, sf::Vector2f mySize, sf::Color myColor, std::string fname, 
	std::string spriteString)
{
	form.setSize(mySize);
	form.setPosition(myPos);
	form.setFillColor(sf::Color::Transparent);
	form.setOutlineThickness(2.5f);
	form.setOutlineColor(sf::Color::Red);

	hitbox.box.setSize(form.getSize());
	hitbox.box.setPosition(form.getPosition());

	myfname = fname;

	sprite = Sprite(spriteString); 
	sprite.setSpritePos(form.getPosition());
}

Interactable::Interactable(std::string str)
{
	std::vector<std::string> params = splitStringToArgs(str);
	form.setPosition(std::stof(params[0]), std::stof(params[1]));
	form.setSize({ std::stof(params[2]), std::stof(params[3]) });
	form.setFillColor({ sf::Uint8(std::stoi(params[4])), sf::Uint8(std::stoi(params[5])), sf::Uint8(std::stoi(params[6])) });
	myfname = params[7];

	hitbox.box.setSize(form.getSize());
	hitbox.box.setPosition(form.getPosition());
	
	std::string spriteText = "";
	for (int i = 8; i < params.size(); i++)
	{
		spriteText += params[i] + ",";
	}
	sprite = Sprite(spriteText);

	form.setFillColor(sf::Color::Transparent);
	form.setOutlineThickness(2.5f);
	form.setOutlineColor(sf::Color::Red);
}

void Interactable::setSprite(std::string fname, int fps, sf::Vector2f pos, sf::Vector2f sheetPos, sf::Vector2f size)
{
}

std::string Interactable::interactableInfoToString()
{
	std::string data = "";
	data += std::to_string(form.getPosition().x) + "," + std::to_string(form.getPosition().y) + ",";
	data += std::to_string(form.getSize().x) + "," + std::to_string(form.getSize().y) + ",";
	data += std::to_string(form.getFillColor().r) + "," + std::to_string(form.getFillColor().g) + "," + std::to_string(form.getFillColor().b) + ",";
	data += myfname + ",";
	data += sprite.spriteDataToString();
	return data;
}

Interactable Interactable::interactableFromString(std::string str)
{
	std::vector<std::string> params = splitStringToArgs(str);
	std::cout << "found all args. \n";
	std::string spriteString = "";
	for (int i = 8; i < params.size(); i++)
	{
		spriteString += params[i] + ",";
	}
	//std::cout << "Sprite string: " << spriteString << "\n";
	Interactable inter({ std::stof(params[0]), std::stof(params[1]) }, { std::stof(params[2]), std::stof(params[3]) }, { sf::Uint8(std::stoi(params[4])), sf::Uint8(std::stoi(params[5])), sf::Uint8(std::stoi(params[6])) }, params[7], spriteString); 
	std::cout << "created interactable. \n";
	return inter;
}
