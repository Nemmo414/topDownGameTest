#include "Player.h"
#include <iostream>
#include <cmath>

Player::Player()
{
	position = {0, 0};
	hitbox.type = 0;

	form.setSize({50,50});
	form.setFillColor(sf::Color::Blue);
	form.setPosition(position);

	sprite.sprite.setTexture(*ResourceManager::getTexture("Resources/Textures/Player.png"));
	sprite.fake3D = true;

	hitbox.box.setSize({sprite.getSize().x, (sprite.getSize().y / 10) * 4 });
	hitbox.box.setFillColor(sf::Color::Transparent);
	hitbox.box.setOutlineColor(sf::Color::Red);
	hitbox.box.setOutlineThickness(2.5);

	game = nullptr;
}

Player::Player(sf::Vector2f pos, float speed, sf::Vector2f hitboxSize, std::string spriteData)
{
	position = pos;
	moveSpeed = speed;
	form.setSize(hitboxSize);
	form.setFillColor(sf::Color::Blue);
	form.setPosition(position);

	sprite = Sprite(spriteData);

	game = nullptr;
}

void Player::update()
{
	/*
	colliding = false;
	std::vector<Wall> walls = *game->walls;

	//CLICKING
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z) == true and Zready == true)
	{
		onClick();
	}
	Zready = !sf::Keyboard::isKeyPressed(sf::Keyboard::Z);

	//TEXTBOX SCROLLING
	if (game->textbox->active)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) and downReady == true and game->textbox->choiceTexts.size() > 0)
		{
			std::cout << "number of choices: " << game->textbox->choiceTexts.size() << "\n";

			if (game->textbox->currentChoiceIndex < (game->textbox->choiceTexts.size() - 1))
				game->textbox->currentChoiceIndex++;
			else
				game->textbox->currentChoiceIndex = 0;
			std::cout << "Moved choice index to: " << game->textbox->currentChoiceIndex << "\n";
		}
		downReady = !sf::Keyboard::isKeyPressed(sf::Keyboard::Down);

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) and upReady == true and game->textbox->choiceTexts.size() > 0)
		{
			std::cout << "number of choices: " << game->textbox->choiceTexts.size() << "\n";
			if (game->textbox->currentChoiceIndex > 0)
				game->textbox->currentChoiceIndex--;
			else
				game->textbox->currentChoiceIndex = game->textbox->choiceTexts.size() - 1;
			std::cout << "Moved choice index to: " << game->textbox->currentChoiceIndex << "\n";
		}
		upReady = !sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
	}
	if (game->menusOpen)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) and downReady == true and game->menus[0].optionTexts.size() > 0)
		{
			std::cout << "number of choices: " << game->menus[0].optionTexts.size() << "\n";

			if (game->menus[0].optionIndex < (game->menus[0].optionTexts.size() - 1))
				game->menus[0].optionIndex++;
			else
				game->menus[0].optionIndex = 0;
			std::cout << "Moved choice index to: " << game->menus[0].optionIndex << "\n";
		}
		downReady = !sf::Keyboard::isKeyPressed(sf::Keyboard::Down);

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) and upReady == true and game->menus[0].optionTexts.size() > 0)
		{
			std::cout << "number of choices: " << game->menus[0].optionTexts.size() << "\n";

			if (game->menus[0].optionIndex > 0)
				game->menus[0].optionIndex--;
			else
				game->menus[0].optionIndex = game->menus[0].optionTexts.size() - 1;
			std::cout << "Moved choice index to: " << game->menus[0].optionIndex << "\n";
		}
		upReady = !sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
	}

	//MOVEMENT
	hspeed = ((sf::Keyboard::isKeyPressed(sf::Keyboard::Right) - sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) * moveSpeed) / (1 + (0.41 * (vspeed != 0)));
	vspeed = ((sf::Keyboard::isKeyPressed(sf::Keyboard::Down) - sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) * moveSpeed) / (1 + (0.41 * (hspeed != 0)));
	
	sf::Vector2f hitboxCenter = {(hitbox.box.getPosition().x + (hitbox.box.getSize().x / 2)), (hitbox.box.getPosition().y + (hitbox.box.getSize().y / 2))};
	
	//COLLISIONS
		//V1:
	/*
	for (int i = 0; i < walls.size(); i++)
	{
		sf::Vector2f wallHitboxCenter = { (walls[i].hitbox.box.getPosition().x + (walls[i].hitbox.box.getSize().x / 2)), (walls[i].hitbox.box.getPosition().y + (walls[i].hitbox.box.getSize().y / 2)) };
		
		if (hitbox.box.getGlobalBounds().intersects(walls[i].hitbox.box.getGlobalBounds()))
		{
			//std::cout << "in range" << std::endl;
			colliding = true;

			if (hitboxCenter.x > wallHitboxCenter.x and (hitboxCenter.y > walls[i].hitbox.box.getPosition().y and hitboxCenter.y < walls[i].hitbox.box.getPosition().y + walls[i].hitbox.box.getSize().y)) //desno od zida
			{
				std::cout << "desno" << std::endl;
				hspeed *= (hspeed > 0);
				//position.x = walls[i].hitbox.getCenter().x + (walls[i].hitbox.box.getSize().x / 2);
				//hitbox.box.setPosition({walls[i].hitbox.getCenter().x + walls[i].hitbox.box.getSize().x / 2,hitbox.box.getPosition().y});
			}
			//if (hitbox.box.getPosition().x < walls[i].hitbox.box.getPosition().x + walls[i].hitbox.box.getSize().x)

			if(hitboxCenter.x < wallHitboxCenter.x and (hitboxCenter.y > walls[i].hitbox.box.getPosition().y and hitboxCenter.y < walls[i].hitbox.box.getPosition().y + walls[i].hitbox.box.getSize().y)) //levo od zida
			{
				std::cout << "levo" << std::endl;
				hspeed *= (hspeed < 0);
				//position.x = walls[i].hitbox.getPosition().x - (hitbox.box.getSize().x);
				hitbox.box.setPosition({ walls[i].hitbox.getPosition().x - (hitbox.box.getSize().x),hitbox.box.getPosition().y });
			}
			//if (hitbox.box.getPosition().y + hitbox.box.getSize().y > walls[i].hitbox.box.getPosition().y)

			if (hitboxCenter.y > wallHitboxCenter.y and (hitboxCenter.x > walls[i].hitbox.box.getPosition().x and hitboxCenter.x < walls[i].hitbox.box.getPosition().x + walls[i].hitbox.box.getSize().x)) //ispod zida
			{
				std::cout << "ispod" << std::endl;
				vspeed *= (vspeed > 0);
				//position.y = walls[i].hitbox.getPosition().y + (walls[i].hitbox.box.getSize().y);
				hitbox.box.setPosition({hitbox.getPosition().x, walls[i].hitbox.getPosition().y + (walls[i].hitbox.box.getSize().y) });
			}
			//if (hitbox.box.getPosition().y < walls[i].hitbox.box.getPosition().y + walls[i].hitbox.box.getSize().y)
			if(hitboxCenter.y < wallHitboxCenter.y and (hitboxCenter.x > walls[i].hitbox.box.getPosition().x and hitboxCenter.x < walls[i].hitbox.box.getPosition().x + walls[i].hitbox.box.getSize().x)) //iznad zida
			{
				std::cout << "iznad" << std::endl;
				vspeed *= (vspeed < 0);
				//position.y = walls[i].hitbox.getPosition().y - (hitbox.box.getSize().y);
				//hitbox.box.setPosition({ hitbox.getPosition().x, walls[i].hitbox.getPosition().y - (hitbox.box.getSize().y) });
			}
		}
	}
	
	

	position.x += hspeed * !(game->textbox->active);
	position.y += vspeed * !(game->textbox->active);

	hitbox.box.setPosition(position);

	//if (!colliding)
	{
		//std::cout << "colliding: " << colliding << "\n";
		form.setPosition(hitbox.box.getPosition());
	}

	//std::cout << position.x << "/" << position.y << std::endl;
	
	*/
		//V2:
	position = form.getPosition();
	move(hspeed * (!game->textbox->active and !game->menusOpen) * dt, vspeed * (!game->textbox->active and !game->menusOpen) * dt);
	
}

void Player::onClick()
{
	/*
	std::cout << "Clicked.\n";
	std::vector<Interactable>* interactables = game->interactables;
	std::vector<DynamicObject>* dynamics = game->dynamicObjects;
	//std::cout << game->textbox->textToDisplay.size() << "\n";
	//std::cout << game->textbox->textToDisplay.size() << "\n";
	
	if (game->textbox->active == false)
	{
		bool foundInteraction = false;
		for (int i = 0; i < interactables->size(); i++)
		{
			if (hitbox.box.getGlobalBounds().intersects(interactables->at(i).hitbox.box.getGlobalBounds()))
			{
				foundInteraction = true;
				std::cout << "Interacted with " << &interactables[i] << "\n";
				//std::cout << interactables[i].myText << "\n";
				if (interactables->at(i).scriptIndex == -1)
				{
					game->startScript(interactables->at(i).myfname);
				}
				else
				{
					game->startScript(interactables->at(i).scriptIndex);
				}
				//game->textbox->nextText();
				return;
			}
		}
		if (foundInteraction == false)
		{
			for (int i = 0; i < dynamics->size(); i++)
			{
				if (hitbox.box.getGlobalBounds().intersects(dynamics->at(i).interHitbox.box.getGlobalBounds()))
				{
					foundInteraction = true;
					std::cout << "Interacted with " << &dynamics[i] << "\n";
					//std::cout << interactables[i].myText << "\n";
					if (dynamics->at(i).interactionScriptIndex == -1)
					{
						game->startScript(dynamics->at(i).scriptFname);
					}
					else
					{
						game->startScript(dynamics->at(i).interactionScriptIndex);
					}
					//game->textbox->nextText();
					return;
				}
			}
		}
	}
	else
	{
		if (game->textbox->canReadInput) // mozda citavu funkciju u ovo? ne znam
		{								 // TODO: urediti kad se moze ocitavati input.
			if (game->textbox->picking)
			{
				std::cout << "Made a choice... \n";
				game->textbox->lineIndex = game->textbox->linesToDisplay[game->textbox->lineIndex].responses[game->textbox->currentChoiceIndex].second;
				game->textbox->picking = false;
				std::cout << "jumping to line " << game->textbox->lineIndex << "\n";
			}
			game->textbox->nextText();
		}
	}
	*/
}
//banger relikvija, ima predobra imena
/*
bool Player::touchingAnything(std::vector<Wall> walls)
{
	bool freaky = false;	// ovo je najgore ime za promenjivu koje sam ikad smislio.
	for (int i = 0; i < walls.size(); i++)
	{
		freaky += (hitbox.box.getGlobalBounds().intersects(walls[i].hitbox.box.getGlobalBounds()));
	}
	//std::cout << "Freaky: " << freaky << "\n";
	return freaky;
}
*/
void Player::move(float hs, float vs)
{
	/*
	int step = 10;
	for (int i = 0; i < step; i++)
	{
		hitbox.box.setPosition(hitbox.box.getPosition().x + hs/10.f, hitbox.box.getPosition().y);
		i += step * touchingAnything(*game->walls);
		hitbox.box.setPosition(hitbox.box.getPosition().x - (hs / 10.f) * touchingAnything(*game->walls), hitbox.box.getPosition().y);
	}

	for (int i = 0; i < step; i++)
	{
		hitbox.box.setPosition(hitbox.getPosition().x, hitbox.getPosition().y + vs / 10.f);
		i += step * touchingAnything(*game->walls);
		hitbox.box.setPosition(hitbox.getPosition().x, hitbox.getPosition().y - (vs / 10.f) * touchingAnything(*game->walls));
	}
	form.setPosition(hitbox.getPosition());
	sprite.setSpritePos({ hitbox.getPosition().x, hitbox.getPosition().y - (sprite.getSize().y / 10) * 6});
	*/
}
