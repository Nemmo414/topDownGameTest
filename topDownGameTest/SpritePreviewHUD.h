#pragma once
#include "EditorHUDItem.h"
#include "Sprite.h"

class SpritePreviewHUD : public EditorHUDItem
{
public:
	SpritePreviewHUD(sf::Vector2f pos, std::string name, Sprite* associated_sprite, sf::Font* f);
	SpritePreviewHUD();
	void setPosition(sf::Vector2f pos);
	void refresh();
	void autoRescaleSprite();
	sf::Sprite m_image;
	Sprite* m_sprite;
	std::string m_name;
	sf::Vector2f m_textOffset = {38.f , 8.f};
	sf::Vector2f m_spriteOffset = {5.f , 8.f};

};

