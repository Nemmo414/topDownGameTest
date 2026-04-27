#include "Line.h"

Line::Line()
{
	targetIndex = 0;
	text = "";
}

Line::Line(std::string c, int i, int a, char specialTarget, std::vector<std::pair<std::string, int>> _responses, std::vector<std::string> _args, bool isEvent, bool isQuestion)
{
	text = c;
	targetIndex = i;
	altIndex = a;
	targetChar = specialTarget;
	responses = _responses;
	eventArgs = _args;
	event = isEvent;
	question = isQuestion;
}
