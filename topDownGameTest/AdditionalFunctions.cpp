#include "AdditionalFunctions.h"

sf::FloatRect getViewBounds(sf::View& view)
{
    sf::FloatRect rt;
    rt.left = view.getCenter().x - view.getSize().x / 2.f;
    rt.top = view.getCenter().y - view.getSize().y / 2.f;
    rt.width = view.getSize().x;
    rt.height = view.getSize().y;
    return rt;
}

std::string removeSpace(std::string str)
{
    std::string finalString = "";
    for (int i = 0; i < str.size(); i++)
    {
        if (!isspace(str[i]))
        {
            finalString += str[i];
        }
    }
    return finalString;
}

std::string getExtension(std::string str)
{
    std::string extension = "";
    int lastDotIndex = -1;
    for (int i = 0; i < str.size(); i++)
    {
        if (str[i] == '.')
        {
            lastDotIndex = i;
        }
    }
    for (int i = lastDotIndex; i < str.size(); i++)
    {
        extension += str[i];
    }
    return extension;
}

bool file_exists(const std::string& name)
{
    if (FILE* file = fopen(name.c_str(), "r")) {
        fclose(file);
        return true;
    }
    else {
        return false;
    }
}
