#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>

class Combatant
{
public:
	std::string name;
	sf::Sprite sprite;
	int _maxHp;
	int _currentHp;
	int _baseAttack;
	int _currentAttack;

	std::string attack;
	Combatant();
	Combatant(std::string _name, sf::Texture& _texture, std::string _move);
};

