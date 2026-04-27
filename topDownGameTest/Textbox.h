#pragma once
#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include "Line.h"
#include "Global.h"

class Textbox
{
public:
	sf::RectangleShape box;
	sf::RectangleShape choiceBox;
	sf::RectangleShape marker;
	std::vector<sf::Text> choiceTexts;

	Global* global;
	Line* currentLine;

	sf::Text displayText;
	sf::Font font;
	std::vector<std::string> textToDisplay;
	std::vector<Line> linesToDisplay;

	bool active = false;
	bool picking = false;
	bool canReadInput = true;
	bool currentLineIsEvent = false;
	bool currentLineIsQuestion = false;
	int lineIndex = 0;

	int currentChoiceIndex = 0;

	Textbox();
	void drawText();
	void nextText();
	//bool fileToVector(std::string _filename);
	void addText(std::string add);
	void turnOff();
	void turnOn();
	void showChoiceBox();
	void hideChoiceBox();
	void updateMarker();
	std::pair<std::string, int> getResponse(int index, std::string str);
	std::string getArgument(int i, std::string str);
	Line lineFromString(std::string str);
	std::vector<Line> fileToVector(std::string _filename);
	void executeEvent(Line line);
	bool solveQuestion(Line line);
private:
	Line dialogueFromString(std::string str);
	Line eventFromString(std::string str);
	Line questionFromString(std::string str);
};

