#include "Wall.h"

Wall::Wall(sf::Vector2f size, sf::Vector2f pos, sf::Color color)
{
	form.setSize(size);
	form.setPosition(pos);
	form.setFillColor(color);

	hitbox.box.setSize(form.getSize());
	hitbox.box.setPosition(form.getPosition());
}

std::string Wall::wallInfoToString()
{
	std::string data = "";
	data += std::to_string(form.getSize().x) + "," + std::to_string(form.getSize().y) + ",";
	data += std::to_string(form.getPosition().x) + "," + std::to_string(form.getPosition().y) + ",";
	//data += std::to_string(form.getFillColor().r) + "," + std::to_string(form.getFillColor().g) + "," + std::to_string(form.getFillColor().b) + ",";
	data += std::to_string(form.getFillColor().r) + "," + std::to_string(form.getFillColor().g) + "," + std::to_string(form.getFillColor().b) + ",";
	return data;
}

Wall Wall::wallFromString(std::string str)
{
	std::cout << "\n\n\n MAKING WALL \n\n\n";
	std::vector<std::string> params = splitStringToArgs(str); // split to args
	//Wall wall({ std::stof(params[0]), std::stof(params[1]) }, { std::stof(params[2]), std::stof(params[3]) }, sf::Color( sf::Uint32(std::stol(params[4]))) ); //TODO: popraviti out of range boje
	Wall wall({ std::stof(params[0]), std::stof(params[1]) }, { std::stof(params[2]), std::stof(params[3]) }, sf::Color(sf::Uint8(std::stoi(params[4])), sf::Uint8(std::stoi(params[5])), sf::Uint8(std::stoi(params[6]))));
	std::cout << "\n\n MADE WALL \n\n";
	return wall;
}

Wall::Wall()
{

}