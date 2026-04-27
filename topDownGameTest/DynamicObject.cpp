#include "DynamicObject.h"

DynamicObject::DynamicObject()
{
}

std::string DynamicObject::dynamicObjectToString()
{
	std::string data = "";
	data += std::to_string(position.x) + "," + std::to_string(position.y) + ",";
	data += std::to_string(wall.hitbox.box.getSize().x) + "," + std::to_string(wall.hitbox.box.getSize().y) + ",";
	data += std::to_string(wallOffset.x) + "," + std::to_string(wallOffset.y) + ",";
	data += std::to_string(interHitbox.box.getSize().x) + "," + std::to_string(interHitbox.box.getSize().y) + ",";
	data += scriptFname + ",";
	data += updateFname + ",";
	data += std::to_string(solid) + ",";
	data += sprite.spriteDataToString();
	return data;
}

DynamicObject::DynamicObject(sf::Vector2f pos, sf::Vector2f wallSize, sf::Vector2f wallOffset, 
	sf::Vector2f interSize, std::string scriptFile, std::string updateFile, bool isSolid, std::string spriteFile, 
	sf::Vector2f spriteSheetPos, sf::Vector2f spriteWorldSize, float spriteScale, int spriteFps, bool fake3d)
{
	position = pos;
	//interHitbox.box.setOrigin(interHitbox.box.getSize().x / 2, interHitbox.box.getSize().y / 2);
	interHitbox.box.setPosition(pos);
	interHitbox.box.setSize(interSize);

	scriptFname = scriptFile;
	updateFname = updateFile;

	solid = isSolid;

	spriteFname = spriteFile;

	//wall.hitbox.box.setOrigin(wall.hitbox.box.getSize().x / 2, wall.hitbox.box.getSize().y / 2);
	wall.hitbox.box.setPosition(pos + wallOffset);
	wall.hitbox.box.setSize(wallSize);
	//wall.form.setOrigin(wall.form.getSize().x / 2, wall.form.getSize().y / 2);
	wall.form.setSize(wallSize);
	wall.form.setPosition(wall.hitbox.getPosition());
	wall.form.setFillColor(sf::Color::Transparent);
	wall.form.setOutlineThickness(2.5f);
	wall.form.setOutlineColor(sf::Color::Red);

	sprite.myT = ResourceManager::getTexture(spriteFile);
	sprite.myFilename = spriteFile;
	sprite.posInSheet = spriteSheetPos;
	sprite.sprite.setPosition(pos);
	sprite.fps = spriteFps;
	sprite.size = spriteWorldSize;
	sprite.sprite.setTexture(*sprite.myT); 
	sprite.sprite.setTextureRect(sf::IntRect(sprite.posInSheet.x * sprite.size.x, sprite.posInSheet.y * sprite.size.y, sprite.size.x, sprite.size.y));
	sprite.setSpritePos(pos);
	sprite.fake3D = fake3d;
}

DynamicObject::DynamicObject(sf::Vector2f pos, sf::Vector2f wallSize, sf::Vector2f wallOffset, sf::Vector2f interSize, std::string scriptFile, std::string updateFile, bool isSolid, std::string spriteString)
{
	position = pos;
	//interHitbox.box.setOrigin(interHitbox.box.getSize().x / 2, interHitbox.box.getSize().y / 2);
	interHitbox.box.setPosition(pos);
	interHitbox.box.setSize(interSize);

	//wall.hitbox.box.setOrigin(wall.hitbox.box.getSize().x / 2, wall.hitbox.box.getSize().y / 2);
	wall.hitbox.box.setPosition(pos + wallOffset);
	wall.hitbox.box.setSize(wallSize);
	//wall.form.setOrigin(wall.form.getSize().x / 2, wall.form.getSize().y / 2);
	wall.form.setSize(wallSize);
	wall.form.setPosition(wall.hitbox.getPosition());
	wall.form.setFillColor(sf::Color::Transparent);
	wall.form.setOutlineThickness(2.5f);
	wall.form.setOutlineColor(sf::Color::Red);

	sprite = Sprite(spriteString);
}

DynamicObject::DynamicObject(sf::Vector2f pos, sf::Vector2f wallSize, sf::Vector2f wallOffset, sf::Vector2f interSize, std::string scriptFile, std::string updateFile, bool isSolid)
{
	position = pos;
	//interHitbox.box.setOrigin(interHitbox.box.getSize().x / 2, interHitbox.box.getSize().y / 2);
	interHitbox.box.setPosition(pos);
	interHitbox.box.setSize(interSize);

	//wall.hitbox.box.setOrigin(wall.hitbox.box.getSize().x / 2, wall.hitbox.box.getSize().y / 2);
	wall.hitbox.box.setPosition(pos + wallOffset);
	wall.hitbox.box.setSize(wallSize);
	//wall.form.setOrigin(wall.form.getSize().x / 2, wall.form.getSize().y / 2);
	wall.form.setPosition(wall.hitbox.getPosition());
	wall.form.setSize(wallSize);

	hasSprite = false;

}

DynamicObject::DynamicObject(std::string str)
{
	std::vector<std::string> args = splitStringToArgs(str);

	position = {std::stof(args[0]), std::stof(args[1])};
	wall.hitbox.box.setSize({ std::stof(args[2]), std::stof(args[3]) });
	wallOffset = { std::stof(args[4]), std::stof(args[5]) };
	wall.hitbox.box.setPosition(position + wallOffset);
	wall.form.setSize(wall.hitbox.box.getSize());
	wall.form.setPosition(wall.hitbox.getPosition());
	wall.form.setFillColor(sf::Color::Transparent);
	wall.form.setOutlineThickness(2.5f);
	wall.form.setOutlineColor(sf::Color::Red);

	interHitbox.box.setPosition(position);
	interHitbox.box.setSize({ std::stof(args[6]), std::stof(args[7]) });
	scriptFname = args[8];
	updateFname = args[9];
	solid = std::stoi(args[10]);

	std::string spriteStr = "";
	for (int i = 11; i < args.size(); i++)
	{
		spriteStr += args[i] + ",";
	}

	sprite = Sprite(spriteStr);
}

void DynamicObject::update(sf::Time dt)
{
	if (hasSprite)
	{
		sprite.updateSprite(dt);
		sprite.setSpritePos(position);
	}

	interHitbox.box.setPosition(position);
	wall.hitbox.box.setPosition(position);
	wall.form.setPosition(position);
}
