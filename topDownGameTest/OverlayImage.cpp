#include "OverlayImage.h"

OverlayImage::OverlayImage(sf::Vector2f size, sf::Color color, std::string textureFile, bool _sprite, bool _shape, int _fps, float scale)
{
	

	hasShape = _shape;
	hasSprite = _sprite;
	if (hasSprite)
	{
		sprite = Sprite({ 0,0 }, { 0,0 }, _fps, textureFile, "", size, {scale, scale}, false); // TODO: popraviti scale
		/*
		texture = ResourceManager::getTexture(textureFile);
		sprite.sprite.setTexture(*texture);
		*/
	}
	/*
	sprite.sprite.setColor(color);
	sprite.fps = _fps;
	sprite.setSpritePos({0, 0});
	sprite.setSpritePosInSheet({0,0});
	sprite.sprite.setScale(scale, scale);
	shape.setFillColor(color);
	shape.setSize(size);
	*/
}