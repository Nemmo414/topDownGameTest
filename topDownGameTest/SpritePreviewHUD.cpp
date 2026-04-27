#include "SpritePreviewHUD.h"

SpritePreviewHUD::SpritePreviewHUD(sf::Vector2f pos, std::string name, Sprite* associated_sprite, sf::Font* f)
{
	m_hasRect = true;
	m_hasText = true;

	m_rect.setPosition(pos);
	m_rect.setFillColor(sf::Color::Black);
	m_rect.setSize({120,40});

	m_text.setPosition(pos + m_textOffset);
	m_text.setFont(*f);
	m_text.setCharacterSize(16.f);
	m_name = name;
	m_text.setString(m_name);

	m_sprite = associated_sprite;

	m_image.setTexture(*m_sprite->myT);
	refresh();
	//m_image.setScale({m_sprite->sprite.getLocalBounds().getSize().x / 16, m_sprite->sprite.getLocalBounds().getSize().y / 16});
	m_image.setPosition(m_rect.getPosition() + m_spriteOffset);

	//autoRescaleSprite();
}

SpritePreviewHUD::SpritePreviewHUD()
{
	m_hasRect = true;
	m_hasText = true;
	m_sprite = nullptr;

	setFillColorShape(sf::Color::Black);
	setPosition({ 500,500 });
	setSize({ 120,32 });

	setPositionText(getPositionShape() + m_textOffset);
	setCharacterSize(16.f);
	m_name = "Fat_test";
	setString(m_name);
}

void SpritePreviewHUD::setPosition(sf::Vector2f pos)
{
	m_rect.setPosition(pos);
	m_text.setPosition(pos + m_textOffset);
	m_image.setPosition(pos + m_spriteOffset);
}

void SpritePreviewHUD::refresh()
{
	m_text.setString(m_sprite->myName);
	//m_image.setTexture(*m_sprite->myT);

	m_text.setPosition(m_rect.getPosition() + m_textOffset);
	m_image.setPosition(m_rect.getPosition() + m_spriteOffset);

	autoRescaleSprite();
}

void SpritePreviewHUD::autoRescaleSprite()
{
	//std::cout << "GAHHHHHHHHHHHHHHHHHHHHHHH\n";
	//std::cout << m_image.getGlobalBounds().getSize().x << " / " << m_image.getGlobalBounds().getSize().y<< "\n";
	m_image.setScale({(float)(24.f / m_image.getGlobalBounds().getSize().x), (float)(24.f / m_image.getGlobalBounds().getSize().y) });
	//m_image.setScale(0.5, 0.5);
	//std::cout << m_image.getGlobalBounds().getSize().x << " / " << m_image.getGlobalBounds().getSize().y << "\n";
}

