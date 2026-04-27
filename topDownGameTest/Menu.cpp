#include "Menu.h"

Menu::Menu()
{
	//test
	boxPos = {25.f, 100.f};

	font.loadFromFile("Resources/Fonts/Minecraft.ttf");
	for (int i = 0; i < options.size(); i++)
	{
		sf::Text newText;
		newText.setFont(font);
		newText.setCharacterSize(24.f);
		newText.setString(options[i].myText);
		optionTexts.push_back(newText);
	}
	box.setFillColor(sf::Color::Black);
	box.setOutlineColor(sf::Color::White);
	box.setOutlineThickness(1);
	box.setPosition(boxPos);
	box.setSize({ 40.f, optionTexts.size() * optionHeight});

	optionIndex = 0;
}

Menu::Menu(std::string menuFile)
{
	optionIndex = 0;
}

void Menu::setStrings()
{
	std::cout << "setStrings called\n";
	for (int i = 0; i < options.size(); i++)
	{
		std::cout << "added string: " << options[i].myText << "\n";
		sf::Text newText;
		newText.setFont(font);
		newText.setCharacterSize(24.f);
		newText.setString(options[i].myText);
		newText.setPosition(boxPos.x + 8, boxPos.y + (optionHeight * i));
		optionTexts.push_back(newText);
	}
	box.setFillColor(sf::Color::Black);
	box.setOutlineColor(sf::Color::White);
	box.setOutlineThickness(1);
	box.setPosition(boxPos);
	//box.setSize({ 40.f, optionTexts.size() * optionHeight });
	box.setSize({ 200, 300 });

	cursor.setFillColor(sf::Color::Yellow);
	cursor.setSize({16,8});
	cursor.setPosition(boxPos.x + box.getSize().x + 8, boxPos.y + (optionHeight * optionIndex));
}

void Menu::updateCursor()
{
	cursor.setPosition(boxPos.x + box.getSize().x + 8, boxPos.y + (optionHeight * optionIndex) + 11.5f);
}

void Menu::drawAll(sf::RenderWindow* window)
{
	//window->clear(sf::Color(75, 0, 0, 255));

	window->draw(box);
	for (int i = 0; i < optionTexts.size(); i++)
	{
		window->draw(optionTexts[i]);
		std::string s = optionTexts[i].getString();
		//std::cout << "drawing text: " << s << "\n";
	}
	window->draw(cursor);

	//window->display();
}
