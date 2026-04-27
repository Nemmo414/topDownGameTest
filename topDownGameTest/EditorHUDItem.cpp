#include "EditorHUDItem.h"

EditorHUDItem::EditorHUDItem()
{
    //m_rect.setSize(0,0);
    m_hasRect = true;
    m_hasText = true;
}

EditorHUDItem::EditorHUDItem(bool r, bool t)
{
    m_hasRect = r;
    m_hasText = t;
}


bool EditorHUDItem::checkClick(sf::Vector2i mousePos, sf::RenderWindow* window)
{
    auto transPos = window->mapPixelToCoords(mousePos);
    return (m_rect.getGlobalBounds().contains(transPos));
}

void EditorHUDItem::draw(sf::RenderWindow* window)
{
    if(m_hasRect)
    {
        window->draw(m_rect);
    }
    if (m_hasText)
    {
        window->draw(m_text);
    }
}

void EditorHUDItem::setCharacterSize(int s)
{
    m_text.setCharacterSize(s);
}

void EditorHUDItem::setFont(sf::Font& f)
{
    m_text.setFont(f);
}


void EditorHUDItem::setString(std::string s)
{
    m_text.setString(s);
}

void EditorHUDItem::setFillColorText(sf::Color c)
{
    m_text.setFillColor(c);
}

void EditorHUDItem::setOutlineColorText(sf::Color c)
{
    m_text.setOutlineColor(c);
}

void EditorHUDItem::setOutlineThicknessText(float thicc)
{
    m_text.setOutlineThickness(thicc);
}

void EditorHUDItem::setPositionText(sf::Vector2f pos)
{
    m_text.setPosition(pos);
}

void EditorHUDItem::setPositionText(float x, float y)
{
    m_text.setPosition(x, y);
}


void EditorHUDItem::setSize(sf::Vector2f size)
{
    m_rect.setSize(size);
}

void EditorHUDItem::setFillColorShape(sf::Color c)
{
    m_rect.setFillColor(c);
}

void EditorHUDItem::setOutlineColorShape(sf::Color c)
{
    m_rect.setOutlineColor(c);
}

void EditorHUDItem::setOutlineThicknessShape(float thicc)
{
    m_rect.setOutlineThickness(thicc);
}

void EditorHUDItem::setPositionShape(sf::Vector2f pos)
{
    m_rect.setPosition(pos);
}

void EditorHUDItem::setPositionShape(float x, float y)
{
    m_rect.setPosition(x, y);
}

void EditorHUDItem::setDefaultButtonStats(sf::Vector2f pos, int charSize, std::string caption)
{
    m_rect.setPosition(pos);
    m_rect.setFillColor(sf::Color(30, 100, 194));

    m_text.setCharacterSize(charSize);
    m_text.setString(caption);
    m_text.setFillColor(sf::Color::White);

    m_rect.setSize({ (float)m_text.getLocalBounds().width + (charSize / 2), (float)charSize * 1.5f});
    m_text.setPosition(pos.x + (int)(charSize / 4), pos.y + (m_rect.getSize().y / 10));
}

void EditorHUDItem::setDefaultButtonStats(sf::Vector2f pos, int charSize, std::string caption, sf::Vector2f forcedSize)
{
    m_rect.setPosition(pos);
    m_rect.setFillColor(sf::Color(30, 100, 194));

    if (caption != "")
    {
        m_text.setCharacterSize(charSize);
        m_text.setString(caption);
        m_text.setFillColor(sf::Color::White);
        m_hasText = true;
    }

    m_rect.setSize(forcedSize);
    m_text.setPosition(pos.x + (int)(charSize / 4), pos.y + (m_rect.getSize().y / 10));
}

sf::Vector2f EditorHUDItem::getPositionShape()
{
    return m_rect.getPosition();
}

sf::Vector2f EditorHUDItem::getSize()
{
    return m_rect.getSize();
}

