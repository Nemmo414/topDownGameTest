#include "Combatant.h"

Combatant::Combatant()
{
	name = "h";
	attack = "fake.txt";
	_baseAttack = 1;
	_currentAttack = _baseAttack;
	_maxHp = 1;
	_currentHp = 1;
}

Combatant::Combatant(std::string _name, sf::Texture& _texture, std::string _move)
{
	sprite.setTexture(_texture);

	name = _name;
	attack = _move;

	if (name == "Me?")
	{
		sprite.setColor(sf::Color::Yellow);
	}
}
