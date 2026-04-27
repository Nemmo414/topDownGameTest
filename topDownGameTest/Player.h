#pragma once
#include "Hitbox.h"
#include "Game.h"

class Player
{
public:
	Game* game;
	sf::Vector2f position;
	float hspeed = 0;
	float vspeed = 0;
	float moveSpeed = 310.f;
	float dt = 0.0f;
	bool Zready = true;
	bool upReady = true;
	bool downReady = true;
	bool colliding = false;
	sf::RectangleShape form;
	Hitbox hitbox;
	Sprite sprite;

	Player();
	Player(sf::Vector2f pos, float speed, sf::Vector2f hitboxSize, std::string spriteData);
	void update();
	void onClick();
	//bool touchingAnything(std::vector<Wall> walls);
	void move(float hs, float vs);
};

