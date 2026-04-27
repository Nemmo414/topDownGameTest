#pragma once
#include <SFML/Graphics.hpp>
#include "Consts.h"

class EditorHUDItem
{
public:
	bool m_active = true;
	//TODO: (HITNO!) dodati ovima i neki pointer za "required entity" bez kojeg se gase ali sa kojim se ne pale.
	//               Ideja za ime: grandparent/ancestor

	EditorHUDItem* m_parent = nullptr;
	EditorHUDItem* m_child = nullptr;
	sf::RectangleShape m_rect;
	sf::Text m_text;
	bool m_inseparableFromParent = true;
	bool m_hasRect = true;
	bool m_hasText = true;
	bool m_clickable = true;
	std::vector<int> m_events = { EditorHUDEvents::None };

	EditorHUDItem();
	EditorHUDItem(bool r, bool t);
	bool checkClick(sf::Vector2i mousePos, sf::RenderWindow* window);
	void draw(sf::RenderWindow* window);

	void setCharacterSize(int s);
	void setFont(sf::Font& f);
	void setString(std::string s);
	void setFillColorText(sf::Color c);
	void setOutlineColorText(sf::Color c);
	void setOutlineThicknessText(float thicc);
	void setPositionText(sf::Vector2f pos);
	void setPositionText(float x, float y);

	void setSize(sf::Vector2f size);
	void setFillColorShape(sf::Color c);
	void setOutlineColorShape(sf::Color c);
	void setOutlineThicknessShape(float thicc);
	void setPositionShape(sf::Vector2f pos);
	void setPositionShape(float x, float y);

	void setDefaultButtonStats(sf::Vector2f pos, int charSize, std::string caption);
	void setDefaultButtonStats(sf::Vector2f pos, int charSize, std::string caption, sf::Vector2f forcedSize);

	sf::Vector2f getPositionShape();
	sf::Vector2f getSize();
};

