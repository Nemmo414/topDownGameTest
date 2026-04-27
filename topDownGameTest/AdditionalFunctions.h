#pragma once
#include <SFML/Graphics.hpp>
#include <fstream>

sf::FloatRect getViewBounds(sf::View& view);
std::string removeSpace(std::string str);
std::string getExtension(std::string str);
bool file_exists(const std::string& name); 
