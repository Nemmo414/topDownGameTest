#pragma once
//#include <cstdio>
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include "Sprite.h"
//#include "RoomEditorECS.h"

using entity = std::size_t;

//inline entity entity_count = 0;

//entity createEntity();


struct spriteComponent
{
	sf::Vector2f pos;
	Sprite sprite;
};

struct transformComponent
{
	sf::Vector2f pos;
	sf::Vector2f vel;
	sf::Vector2f spd;
};

struct movement_component
{

};

struct interactionComponent
{
	sf::RectangleShape hitbox;
	std::string scriptId;
};

struct interacterComponent
{
	sf::RectangleShape hitbox;
	sf::Vector2f posOffset;
};

struct hitboxComponent
{
	sf::RectangleShape box;
	sf::Vector2f posOffset;
	bool solid = true;
};

struct registry
{
	std::unordered_map<entity, spriteComponent> sprites;
	std::unordered_map<entity, transformComponent> transforms;
	std::unordered_map<entity, movement_component> movement_comps;
	std::unordered_map<entity, interactionComponent> interaction_comps;
	std::unordered_map<entity, interacterComponent> interacter_comps;
	std::unordered_map<entity, hitboxComponent> hitboxes;
};

bool touchingAnything(registry& reg, entity e, int number_of_entites);

void deleteEntity(registry& reg, entity e);


struct spriteSystem
{
	void update(registry& reg, entity e, float dt)
	{
		//for (int e = 1; e <= entity_count; e++)
		{
			if (reg.sprites.contains(e))
			{
				reg.sprites[e].sprite.updateSprite(sf::seconds(dt));
			}
		}
	}
	void render(registry& reg, sf::RenderWindow* window)
	{
		for (int e = 1; e <= 1; e++)
		{
			if (reg.sprites.contains(e))
			{
				reg.sprites[e].sprite.sprite.setPosition(reg.sprites[e].pos);
				window->draw(reg.sprites[e].sprite.sprite);
			}
		}
	}
};

struct transformSystem
{
	//float dt = 0.1f;

	void update(registry& reg, entity e, float dt, int number_of_entites)
	{
		//for (int e = 1; e <= entity_count; e++)
		{
			if (reg.transforms.contains(e))
			{
				if ((reg.hitboxes.contains(e) == false or reg.hitboxes[e].solid == false))
				{
					reg.transforms[e].pos.x += reg.transforms[e].vel.x * dt;
					reg.transforms[e].pos.y += reg.transforms[e].vel.y * dt;
					reg.hitboxes[e].box.setPosition(reg.transforms[e].pos + reg.hitboxes[e].posOffset);
				}
				else
				{
					float xspd = (reg.transforms[e].vel.x * dt) / 10.f;
					float yspd = (reg.transforms[e].vel.y * dt) / 10.f;
					//std::cout << e << " : " << xspd << " / " << yspd << "\n";
					for (int i = 0; i < 10; i++)
					{
						reg.transforms[e].pos = sf::Vector2f(reg.transforms[e].pos.x + xspd, reg.transforms[e].pos.y);
						reg.hitboxes[e].box.setPosition(reg.transforms[e].pos + reg.hitboxes[e].posOffset);
						i += 10 * touchingAnything(reg, e, number_of_entites);
						reg.transforms[e].pos = sf::Vector2f(reg.transforms[e].pos.x - xspd * (i >= 10), reg.transforms[e].pos.y);
						reg.hitboxes[e].box.setPosition(reg.transforms[e].pos + reg.hitboxes[e].posOffset);
					}
					for (int i = 0; i < 10; i++)
					{
						reg.transforms[e].pos = sf::Vector2f(reg.transforms[e].pos.x, reg.transforms[e].pos.y + yspd);
						reg.hitboxes[e].box.setPosition(reg.transforms[e].pos + reg.hitboxes[e].posOffset);
						i += 10 * touchingAnything(reg, e, number_of_entites);
						reg.transforms[e].pos = sf::Vector2f(reg.transforms[e].pos.x , reg.transforms[e].pos.y - yspd * (i >= 10));
						reg.hitboxes[e].box.setPosition(reg.transforms[e].pos + reg.hitboxes[e].posOffset);
					}
				}
			}
		}
	}
};

struct movementSystem
{
	void update(registry& reg, entity e)
	{
		//for (int e = 1; e <= entity_count; e++)
		//{
			if (reg.movement_comps.contains(e))
			{
				reg.transforms[e].vel.x = ((sf::Keyboard::isKeyPressed(sf::Keyboard::D) - sf::Keyboard::isKeyPressed(sf::Keyboard::A))) * reg.transforms[e].spd.x;
				reg.transforms[e].vel.y = ((sf::Keyboard::isKeyPressed(sf::Keyboard::S) - sf::Keyboard::isKeyPressed(sf::Keyboard::W))) * reg.transforms[e].spd.y;
			}
			if (reg.interacter_comps.contains(e))
			{
				reg.interacter_comps[e].hitbox.setPosition(reg.transforms[e].pos + reg.interacter_comps[e].posOffset);
			}
			if (reg.sprites.contains(e))
			{
				reg.sprites[e].pos.x = reg.transforms[e].pos.x;
				reg.sprites[e].pos.y = reg.transforms[e].pos.y;
				//std::cout << "Updated movement for " << e << "\n";
			}

			//hitbox se mrda u collision kodu
		//}
	}
};

struct interactionSystem
{
	void update(registry& reg, bool& keyReady)
	{
		if (keyReady and sf::Keyboard::isKeyPressed(sf::Keyboard::Z))
		{
			for (int e = 1; e <= 1; e++)
			{
				if (reg.interacter_comps.contains(e))
				{
					std::cout << "found interacter\n";
					for (int i = 1; i <= 1; i++)
					{
						if (reg.interaction_comps.contains(i) and reg.interacter_comps[e].hitbox.getGlobalBounds().intersects(reg.interaction_comps[i].hitbox.getGlobalBounds()))
						{
							std::cout << "interacted with: " << reg.interaction_comps[i].scriptId << "\n";
							break;
						}
					}
				}
				break;
			}
		}
		keyReady = !sf::Keyboard::isKeyPressed(sf::Keyboard::Z);
	}

	void render(registry& reg, sf::RenderWindow* window)
	{
		for (int e = 1; e <= 1; e++)
		{
			if (reg.interaction_comps.contains(e))
			{
				window->draw(reg.interaction_comps[e].hitbox);
			}
			if (reg.interacter_comps.contains(e))
			{
				window->draw(reg.interacter_comps[e].hitbox);
			}
		}
	}
};

struct hitboxSystem
{
	void update()
	{

	}

	void render(registry& reg ,sf::RenderWindow* window)
	{
		for (int e = 1; e <= 1; e++)
		{
			if (reg.hitboxes.contains(e))
			{
				window->draw(reg.hitboxes[e].box);
			}
		}
	}
};

/*
class ECSGame
{
private:
	registry m_registry;
	transformSystem m_transformSystem;
	movementSystem m_movement;
	spriteSystem m_spriteSystem;
	interactionSystem m_interactionSystem;
	hitboxSystem m_hitboxSystem;

	sf::RenderWindow* window = nullptr;

	bool keyReady = true;

	//editor stvari:
	//RoomEditorECS roomEditor;

public:
	float dt = 0;

	void update()
	{
		for (entity e = 1; e <= 1; e++)
		{
			m_movement.update(m_registry, e);
			m_transformSystem.update(m_registry, e, dt, 1);
			m_spriteSystem.update(m_registry, e, dt);
		}

		m_interactionSystem.update(m_registry, keyReady);
	}

	void render()
	{
		window->clear();
		m_spriteSystem.render(m_registry, window);
		m_interactionSystem.render(m_registry, window);
		m_hitboxSystem.render(m_registry, window);
		window->display();
	}
	registry& getRegistry()
	{
		return m_registry;
	}
	void setWindow(sf::RenderWindow* rw)
	{
		window = rw;
	}

	//debug stvar
	void addEmptyEntity()
	{
		entity e = 1;
		m_registry.transforms[e] = transformComponent
		{
			{0,0},
			{0,0}
		};
	}

	void deleteEntity(entity e)
	{
		m_registry.transforms.erase(e);
		m_registry.sprites.erase(e);
		m_registry.hitboxes.erase(e);
		m_registry.interaction_comps.erase(e);
		m_registry.interacter_comps.erase(e);
		m_registry.movement_comps.erase(e);
		//entity_count--;
	}


	//editor stvari

	void prepEditor()
	{
		//roomEditor.prep();
	}

	void updateEditor()
	{
		//roomEditor.render(window);
	}
};
*/