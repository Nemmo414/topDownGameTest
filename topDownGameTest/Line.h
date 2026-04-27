#pragma once
#include <SFML/Graphics.hpp>

class Line
{
public:
	std::string text;
	int targetIndex;
	int altIndex;
	std::vector<std::string> eventArgs;
	std::vector<std::pair<std::string, int>> responses;
	bool event;
	bool question;
	char targetChar;

	Line();
	Line(std::string c, int i, int a, char specialTarget, std::vector<std::pair<std::string, int>> _responses, std::vector<std::string> _args, bool isEvent, bool isQuestion);
};

