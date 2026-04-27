#include "Global.h"

void Global::addValue(std::string name, std::string value)
{
    for (int i = 0; i < values.size(); i++)
    {
        if (values[i].first == "#EMPTY")
        {
            values[i] = { name, value };
            std::cout << "added: " << name << ":" << value << "\n";
            return;
        }
        if (values[i].first == name)
        {
            values[i].second = value;
            std::cout << "updated " << name << " to " << value << "\n";
            return;
        }
    }
    values.push_back({name, value});
    std::cout << "added: " << name << ":" << value << "\n";
}

void Global::setValue(std::string name, std::string value)
{
    for (int i = 0; i < values.size(); i++)
    {
        if (values[i].first == name)
        {
            values[i].second = value;
            std::cout << "set: " << name << " to " << value << "\n";
            return;
        }
    }
    addValue(name, value);
}

void Global::deleteValue(std::string name)
{
    for (int i = 0; i < values.size(); i++)
    {
        if (values[i].first == name)
        {
            values[i].first = "#EMPTY";
            values[i].second = "N/A";
            std::cout << "deleted value: " << name << "\n";
            return;
        }
    }
    std::cout << "no such value to delete. \n";
}

void Global::listAllValues()
{
    std::cout << "\nLISTING ALL VALUES:\n";
    for (int i = 0; i < values.size(); i++)
    {
        std::cout << values[i].first << " : " << values[i].second << "\n";
    }
}


std::string Global::getValue(std::string name)
{
    for (int i = 0; i < values.size(); i++)
    {
        if (values[i].first == name)
        {
            return values[i].second;
        }
    }
    return "#ERROR";
}
