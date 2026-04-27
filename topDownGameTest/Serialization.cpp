#include "Serialization.h"

std::vector<std::string> splitStringToArgs(std::string str)
{
    std::cout << "splitting string: " << str << "\n";
    std::vector<std::string> result;
    std::string currentArg = "";
    for (int i = 0; i < str.size(); i++)
    {
        if (str[i] == ',')
        {
            std::cout << "found arg: " << currentArg << "\n";
            result.push_back(currentArg);
            currentArg = "";
        }
        else
        {
            currentArg += str[i];
        }
    }
    std::cout << "done finding args, found " << result.size() << " .\n";
    return result;
}

std::vector<std::string> splitStringToEntityData(std::string str)
{
    std::vector<std::string> vec;
    std::string currentArg = "";
    for (int i = 0; i < str.size(); i++)
    {
        if (str[i] == '(' or str[i] == ')')
        {
            if (currentArg.size() > 0)
            {
                std::cout << "Found arg: " << currentArg << " \n";
                vec.push_back(currentArg);
            }
            currentArg = "";
        }
        else
        {
            if (!iswspace(str[i]))
            {
                currentArg += str[i];
            }
        }
    }
    return vec;
}
