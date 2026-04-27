#include "Textbox.h"

Textbox::Textbox()
{
	box.setFillColor(sf::Color::Black);
	box.setOutlineColor(sf::Color::White);
	box.setOutlineThickness(1);
	box.setPosition({ 40, 550 });
	box.setSize({ 1200, 100 });

	font.loadFromFile("Resources/Fonts/Minecraft.ttf");
	displayText.setFont(font);
	displayText.setCharacterSize(24);
	displayText.setPosition({ 45, 555 });
	displayText.setString("test");

	choiceBox.setPosition({856, 312});
	choiceBox.setOutlineThickness(2);
	if (choiceTexts.size() > 0)
	{
		showChoiceBox();
	}
	else
	{
		hideChoiceBox();
	}
	marker.setSize({ 15, 7 });
	marker.setFillColor(sf::Color::White);

	turnOff();
}

void Textbox::drawText()
{
	displayText.setString(linesToDisplay[lineIndex].text);
}

void Textbox::nextText()
{
	if (linesToDisplay.size() == 0 or global->textboxNeedsClosing)
	{
		return;
	}

	//std::cout << "line index: " << lineIndex << "\n";
	currentChoiceIndex = 0;
	int currentLineIndex = lineIndex;
	currentLine = &linesToDisplay[currentLineIndex];
	//int selectedIndex = 0;
	//std::cout << "next text called...\n";
	//std::cout << "size: " << linesToDisplay[lineIndex].text.size() << ", index: " << lineIndex << std::endl;
	choiceTexts.clear();
	hideChoiceBox();
	currentLineIsEvent = currentLine->event;
	currentLineIsQuestion = currentLine->question;
	//std::cout << "line: " << currentLine->text << ", options num: " << currentLine->responses.size() << ", event: " << currentLine->event << "\n";

	//if (currentLineIndex >= linesToDisplay.size())
	//{
		//std::cout << "reached last line.\n";
		//turnOff();
	//}

	if (!currentLineIsEvent and !currentLineIsQuestion)
	{
		drawText();
		if (currentLine->responses.size() > 0)
		{
			std::cout << "found choice \n";
			for (int i = 0; i < currentLine->responses.size(); i++)
			{
				sf::Text t;
				t.setFont(font);
				t.setCharacterSize(24);
				t.setPosition({ 859, 315 + (25.f * i) });
				t.setString(currentLine->responses[i].first);
				choiceTexts.push_back(t);
			}
			showChoiceBox();
			picking = true;
		}
		if (!picking)
		{
			if (currentLine->targetChar == 'n')
			{
				lineIndex++;
			}
			else
				lineIndex = currentLine->targetIndex;
		}
	}
	else if(currentLineIsEvent)
	{
		executeEvent(*currentLine);
		if (currentLine->targetChar == 'n')
		{
			lineIndex++;
		}
		else
			lineIndex = currentLine->targetIndex;
		if(global->textboxWaitTime.asSeconds() <= 0)
			nextText();
	}
	else //question je
	{
		if (solveQuestion(*currentLine))
		{
			lineIndex = currentLine->targetIndex;
		}
		else lineIndex = currentLine->altIndex;
		nextText();
	}
	/* if (linesToDisplay[currentLineIndex].targetChar == 's')
	{
		std::cout << "line index is " << lineIndex << "\n";
		std::cout << "skipping to line " << lineIndex + 1 << "\n";
		lineIndex += 1;
		nextText();
	}
	*/
}

std::vector<Line> Textbox::fileToVector(std::string _filename)
{
	std::vector<Line> script = {};

	std::ifstream inputFile(_filename);
	if (inputFile.is_open() == false)
	{
		std::cout << "Failed to read file: " + _filename + " , are you sure the file exists?" + "\n";
		exit(0); //potencijalno glupa ideja
	}
	//linesToDisplay.clear();

	std::string line;

	while (std::getline(inputFile, line))
	{
		Line l = lineFromString(line);
		if(l.text != "#EMPTY") //sta sam ovde radio? Nemam pojma iskreno, mozda neki return?
			script.push_back(l);
	}
	std::cout << "added " << script.size() << " lines. \n";

	//turnOn(); //uraditi drugde

	inputFile.close();
	return script;
}

Line Textbox::lineFromString(std::string str)
{
	/*
	bool readingDialogue = false;
	bool readingIndex = false;
	bool readingEvent = false;

	bool foundIndex = false;

	std::string lineContent;
	std::string eventContent;
	std::string lineIndexStr;
	std::vector<std::pair<std::string, int>> responses;
	int nextIndex;

	//std::cout << "string length is: " << str.size() << "\n";

	for (int i = 0; i < str.size(); i++)
	{
		if (str[i] == '[' and !readingDialogue)
		{
			readingEvent = true;
		}
		if (readingEvent)
		{
			eventContent += str[i];
		}
		if (str[i] == ']' and !readingDialogue)
		{
			readingEvent = false;
			std::cout << "found event: " << eventContent << "\n";
		}
		//std::cout << "index in string being converted is: " << i << "\n";
		if (i > 0)
		{
			if (str[i - 1] == '"' and !readingIndex and !readingEvent)
			{
				readingDialogue = !readingDialogue;
			}
		}
		if (readingDialogue and str[i] != '"')
		{
			lineContent += str[i];
		}

		if (str[i] == '(' and !readingDialogue and !readingEvent)
		{
			readingIndex = true;
		}
		if (str[i] == ')' and !readingDialogue and !readingEvent)
		{
			readingIndex = false;
		}
		if (readingIndex)
		{
			if (str[i] >= '0' and str[i] <= '9')
			{
				lineIndexStr += str[i];
				foundIndex = true;
			}
		}
		if (str[i] == '{' and !readingEvent)
		{
			responses.push_back(getResponse(i, str));
			//std::cout << "Index before: " << i << "\n";
			while (str[i] != '}')
			{
				i++;
				//std::cout << i << str[i] << "\n";
			}
			//std::cout << "Index rn: " << i << "\n";
		}
	}

	if (foundIndex)
	{
		nextIndex = std::stoi(lineIndexStr);
	}
	else
	{
		nextIndex = 555;
	}
	//std::cout << "line is <" << lineContent << ">, target line is: <" << nextIndex << ">" << "\n";
	if (eventContent.size() > 0)
	{
		Line l(eventContent, nextIndex, responses);
		return l;
	}
	else
	{
		Line l(lineContent, nextIndex, responses);
		return l;
	}
	*/


	char stringType = 'n';

	// n - nista/nothing/NA
	// d - dijalog
	// e - event
	// q - logicka stvar (koju sam nazvao question)

	//nalazenje tipa
	for (int i = 0; i < str.size(); i++)
	{
		if (str[i] == '"')
		{
			stringType = 'd';
			break;
		}
		if (str[i] == '[')
		{
			stringType = 'e';
			break;
		}
		if (str[i] == '/')
		{
			stringType = 'n';
			break;
		}
		if (str[i] == '?')
		{
			stringType = 'q';
			break;
		}
	}
	//std::cout << "Line is: " << stringType << "\n";

	switch (stringType)
	{
	case 'n':
		return Line("#EMPTY", 0, 0, 'f', {}, {}, false, false);
		break;
	case 'd':
		return dialogueFromString(str);
		break;
	case 'e':
		return eventFromString(str);
		break;
	case 'q':
		return questionFromString(str);
		break;
	default:
		return Line("#EMPTY", 0, 0, 'f', {}, {}, false, false);
		break;
	}

}

void Textbox::executeEvent(Line line)
{
	if (line.text == "[ENDDIALOGUE]")
	{
		global->textboxNeedsClosing = true;
		//turnOff();
		std::cout << "executed END event...\n";
	}
	if (line.text == "[MOVEPLAYER]")
	{
		float x = std::stof(line.eventArgs[0]);
		float y = std::stof(line.eventArgs[1]);
		global->playerMove = { x, y };
		std::cout << "executed MOVE event...\n";
	}
	if (line.text == "[ADDVALUE]")
	{
		std::string name = line.eventArgs[0];
		std::string value = line.eventArgs[1];
		global->addValue(name, value);
	}
	if (line.text == "[SETVALUE]")
	{
		std::string name = line.eventArgs[0];
		std::string value = line.eventArgs[1];
		global->setValue(name, value);
	}
	if (line.text == "[DELETEVALUE]")
	{
		std::string name = line.eventArgs[0];
		global->deleteValue(name);
	}
	if (line.text == "[WAIT]")
	{
		global->textboxWaitTime = sf::seconds(std::stof(line.eventArgs[0]));
		canReadInput = false;
		std::cout << "started wait for " << global->textboxWaitTime.asSeconds() << " secs.\n";
	}
	if (line.text == "[CLOSEMENU]")
	{
		global->menuNeedsClosing = true;
		std::cout << "closed current menu.\n";
	}
	if (line.text == "[CLOSEALLMENUS]")
	{
		global->allMenusNeedClosing = true;
		std::cout << "closed all menus.\n";
	}
	std::cout << "an event was executed... \n";
}

bool Textbox::solveQuestion(Line line)
{
	for (int i = 0; i < currentLine->eventArgs.size(); i++)
	{
		if (currentLine->eventArgs[i][0] == '@')
		{
			std::string nameOfValue = "";
			for (int j = 1; j < currentLine->eventArgs[i].size(); j++)
			{
				nameOfValue += currentLine->eventArgs[i][j];
			}
			currentLine->eventArgs[i] = global->getValue(nameOfValue);
			std::cout << "changed argument to " + currentLine->eventArgs[i] + "\n";
		}
	}
	if (currentLine->eventArgs.size() < 3)
	{
		return false; // nesto ne valja
	}
	if (currentLine->eventArgs[1] == ">")
	{
		return (std::stoi(currentLine->eventArgs[0]) > std::stoi(currentLine->eventArgs[2]));
	}
}

Line Textbox::dialogueFromString(std::string str)
{
	std::string text;
	std::string targetText;
	std::vector<std::pair<std::string,int>> responses;

	bool readingText = false;
	bool readingTarget = false;
	bool foundIndex = false;

	int targetIndex = 0;

	for (int i = 0; i < str.size(); i++)
	{
		if (str[i] == '"')
		{
			readingText = !readingText;
		}
		if (readingText)
		{
			if (str[i] != '"')
			{
				text += str[i];
			}
		}
		if (str[i] == '(')
		{
			readingTarget = true;
		}
		if (str[i] == ')')
		{
			readingTarget = false;
		}
		if (readingTarget)
		{
			if ((str[i] >= '0' and str[i] <= '9') or (str[i] == 'n' or str[i] == 's'))
			{
				targetText += str[i];
				foundIndex = true;
			}
		}
		if (str[i] == '{')
		{
			responses.push_back(getResponse(i, str));
			while (str[i] != '}')
			{
				i++;
			}
		}
	}
	if (foundIndex)
	{
		if(targetText != "s" and targetText != "n")
			targetIndex = std::stoi(targetText);
	}
	else
	{
		targetIndex = 555;
	}

	Line l(text, targetIndex, targetIndex, targetText[0], responses, {}, false, false);
	//std::cout << "found: " << text << " with " << responses.size() << " responses, target: " << targetIndex << "\n";
	return l;
}

Line Textbox::eventFromString(std::string str)
{
	std::string text;
	std::string targetText;
	std::vector<std::pair<std::string, int>> responses = {};
	std::vector<std::string> args;

	bool readingText = false;
	bool readingTarget = false;
	bool readingArguments = false;
	bool foundIndex = false;

	int targetIndex = 0;

	for (int i = 0; i < str.size(); i++)
	{
		if (str[i] == '[')
		{
			readingText = true;
		}
		if (str[i] == ']')
		{
			text += str[i];
			readingText = false;
		}

		if (str[i] == '(')
		{
			if (readingText)
			{
				readingArguments = true;
				args.push_back(getArgument(i + 1, str));
			}
			else
				readingTarget = true;
		}
		if (str[i] == ',' and readingArguments)
		{
			args.push_back(getArgument(i + 1, str));
		}
		if (readingText and !readingArguments)
		{
			text += str[i];
		}
		if (str[i] == ')')
		{
			readingArguments = false;
			if (readingTarget)
				readingTarget = false;
		}
		if (readingTarget)
		{
			if ((str[i] >= '0' and str[i] <= '9') or (str[i] == 'n' or str[i] == 's'))
			{
				targetText += str[i];
				foundIndex = true;
			}
		}
	}
	if (foundIndex)
	{
		if(targetText != "n" and targetText != "s")
			targetIndex = std::stoi(targetText);
	}
	else
	{
		targetIndex = 555;
	}

	Line l(text, targetIndex, targetIndex, targetText[0], responses, args, true, false);
	//std::cout << "found event: " << l.text << " with " << l.eventArgs.size() << " arguments, target: " << l.targetIndex << " , event: " << l.event << "\n";

	return l;
}

Line Textbox::questionFromString(std::string str)
{
	//std::cout << "found question\n";

	std::vector<std::string> args = {};
	std::string T1 = "";
	std::string T2 = "";
	bool readingArguments = false;
	bool readingTarget1 = false;
	bool readingTarget2 = false;
	bool foundArgs = false;
	bool foundTarget1 = false;
	bool foundTarget2 = false;

	for (int i = 0; i < str.size(); i++)
	{
		if (str[i] == '(')
		{
			if (foundArgs == false)
			{
				readingArguments = true;
				foundArgs = true;
				args.push_back(getArgument(i + 1, str));
			}
			else if (foundTarget1 == false)
			{
				readingTarget1 = true;
				foundTarget1 = true;
				i++;
			}
			else
			{
				readingTarget2 = true;
				foundTarget2 = true;
				i++;
			}
		}

		if (str[i] == ')')
		{
			readingArguments = false;
			readingTarget1 = false;
			readingTarget2 = false; //OVAJ KOD POJEDNOSTAVITI SVUDA GDE TREBA I MOZE
		}

		if (str[i] == ' ' and readingArguments)
		{
			args.push_back(getArgument(i + 1, str));
		}

		if (readingTarget1)
		{
			std::cout << "reading target 1\n";
			T1 += str[i];
		}

		if (readingTarget2)
		{
			std::cout << "reading target 2\n";;
			T2 += str[i];
		}

	}

	int t1 = 0;
	int t2 = 0;
	if(foundTarget1)
		t1 = std::stoi(T1);
	if(foundTarget2)
		t2 = std::stoi(T2);

	//std::cout << "pitanje, " + T1 + ", " + T2 + "\n";

	Line l("N/A", t1, t2, T2[0], {}, args, false, true);
	//l.question = true; *ZAPAMTI
	return l;
}

std::pair<std::string, int> Textbox::getResponse(int index, std::string str)
{
	bool readingLine = false;
	bool readingIndex = false;
	bool foundIndex = false;
	bool foundLine = false;
	int i = index;
	std::string line;
	std::string s_index;
	int targetIndex;

	//std::cout << "getting response..." << "\n";

	while (str[i] != '}')
	{
		if (str[i] == '"')
		{
			readingLine = !readingLine;
		}
		if (readingLine and str[i] != '"')
		{
			line += str[i];
			foundLine = true;
			//std::cout << "Found: " << line << "\n";
		}

		if (!readingLine and str[i] == '(')
		{
			readingIndex = true;
		}
		if (!readingLine and str[i] == ')')
		{
			readingIndex = false;
		}
		if (readingIndex and str[i] >= '0' and str[i] <= '9')
		{
			s_index += str[i];
			foundIndex = true;
		}
		i++;
	}
	if (!foundLine)
	{
		line = "ERROR";
	}
	if (!foundIndex)
	{
		targetIndex = 555;
	}
	else
	{
		targetIndex = std::stoi(s_index);
	}

	std::pair<std::string, int> r;
	r.first = line;
	r.second = targetIndex;
	return r;
}

std::string Textbox::getArgument(int i, std::string str)
{
	std::string argument;
	bool argumentIsAString = (str[i] == '"'); // za kasnije
	argument += str[i]; // prvi znak uvek moze da bude special character
	i++;

	while (str[i] != ',' and str[i] != ')' and str[i] != ' ')
	{
		//std::cout << "spinning... \n";
		if (isalpha(str[i]) or isdigit(str[i]) or str[i] == '.')
		{
			argument += str[i];
		}
		i++;
	}
	//std::cout << "Found arg: " << argument << "\n";
	return argument;
}

void Textbox::addText(std::string add)
{
	textToDisplay.push_back(add);
}

void Textbox::turnOff()
{
	lineIndex = 0;
	linesToDisplay.clear();
	active = false;
	displayText.setString("idle");
	box.setFillColor(sf::Color(0, 0, 0, 0));
	box.setOutlineColor(sf::Color(255, 255, 255, 0));
	displayText.setFillColor(sf::Color(255, 255, 255, 0));
}

void Textbox::turnOn()
{
	active = true;
	box.setFillColor(sf::Color(0, 0, 0, 255));
	box.setOutlineColor(sf::Color(255, 255, 255, 255));
	displayText.setFillColor(sf::Color(255, 255, 255, 255));
}

void Textbox::showChoiceBox()
{
	std::cout << "show choicebox called... \n";
	choiceBox.setSize({300,choiceTexts.size() * 36.f});
	choiceBox.setFillColor(sf::Color(0, 0, 0, 255));
	choiceBox.setOutlineColor(sf::Color(255, 255, 255, 255));
	choiceBox.setOutlineThickness(2);
}

void Textbox::hideChoiceBox()
{
	choiceBox.setSize({0,0});
	choiceBox.setOutlineThickness(0);
}

void Textbox::updateMarker()
{
	marker.setPosition({835, 327 + (25.f * currentChoiceIndex)});
	if (!picking)
	{
		marker.setSize({0.f, 0.f});
		marker.setOutlineThickness(0);
		marker.setFillColor(sf::Color::Transparent);
	}
	else
	{
		marker.setSize({ 15, 5 });
		marker.setFillColor(sf::Color::White);
	}
}
