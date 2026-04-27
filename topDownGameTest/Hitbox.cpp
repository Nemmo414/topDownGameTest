#include "Hitbox.h"

Hitbox::Hitbox(int _type)
{
	type = _type;
}

Hitbox::Hitbox()
{

}

sf::Vector2f Hitbox::getPosition()
{
	return box.getPosition();
}

sf::Vector2f Hitbox::getCenter()
{
	sf::Vector2f pos;
	pos.x = box.getPosition().x + (box.getSize().x / 2.f);
	pos.y = box.getPosition().y + box.getSize().y / 2.f;
	return pos;
}
