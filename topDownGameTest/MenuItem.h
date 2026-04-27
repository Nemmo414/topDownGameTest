#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>


class MenuItem
{
public:
	std::string myText;
	std::string myEvent;
	int scriptIndex = -1;
	MenuItem();
	MenuItem(std::string f, std::string s);
};

