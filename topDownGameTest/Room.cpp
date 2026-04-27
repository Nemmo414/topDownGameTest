#include "Room.h"

//RELIKVIJE DAVNIH VREMENA
/*
void Room::saveToFile(std::string file)
{
	std::ofstream myFile(file);
	myFile << "<name> \n" << name << "\n</name>\n";

	myFile << "<walls> \n";
	for (int i = 0; i < walls.size(); i++)
	{
		myFile << walls[i].wallInfoToString() + "\n";
	}
	myFile << "</walls> \n";

	myFile << "<interactables> \n";
	for (int i = 0; i < interactables.size(); i++)
	{
		myFile << interactables[i].interactableInfoToString() + "\n";
	}
	myFile << "</interactables> \n";

	myFile << "<dynamic_objects> \n";
	for (int i = 0; i < dynamicObjects.size(); i++)
	{
		myFile << dynamicObjects[i].dynamicObjectToString() + "\n";
	}
	myFile << "</dynamic_objects> \n";
}

void Room::loadFromFile(std::string file)
{
	std::cout << "\n\n\nLOADING ROOM:\n\n\n";
	clear();
	std::ifstream myFile(file);
	std::vector<std::string> content;
	std::string text;
	while (std::getline(myFile, text))
	{
		content.push_back(text);
	}
	for (int i = 0; i < content.size(); i++)
	{
		std::cout << content[i] + "\n";
		if (removeSpace(content[i]) == "<walls>")
		{
			i++;
			while (removeSpace(content[i]) != "</walls>")
			{
				Wall w1;
				walls.push_back(w1.wallFromString(content[i]));
				std::cout << "Loaded wall from: " << content[i] << "\n";
				i++;
			}
		}
		else if (removeSpace(content[i]) == "<interactables>")
		{
			i++;
			while (removeSpace(content[i]) != "</interactables>")
			{
				interactables.push_back(Interactable(content[i]));
				std::cout << "Loaded interactable from: " << content[i] << "\n";
				i++;
			}
			std::cout << "N. of interactables: " << interactables.size() << "\n";
			//std::cout << "\n\n interactable 1 pos: " << interactables[0].form.getPosition().x << " / " << interactables[0].form.getPosition().y << "\n";
		}
		else if (removeSpace(content[i]) == "<dynamic_objects>")
		{
			i++;
			while (removeSpace(content[i]) != "</dynamic_objects>")
			{
				dynamicObjects.push_back(DynamicObject(content[i]));
				std::cout << "Loaded dynamic object from: " << content[i] << "\n";
				i++;
			}
			std::cout << "N. of dynamic objects: " << dynamicObjects.size() << "\n";
			
		}

	}


	std::cout << "\nLOADING DONE\n";
}

void Room::clear()
{
	walls = {};
	interactables = {};
	dynamicObjects = {};
}
*/

entity Room::room_createEntity()
{
	entity e = m_entityCount++;
	return e;
}

void Room::saveToFile(std::string file, registry& reg)
{
	std::cout << "WIP: funcionality for saving the room to " << file << "\n";

	for (int i = 0; i < m_entityCount; i++)
	{
		//TODO: zavrsiti
	}
}

std::string Room::entityDataToString(entity e, registry& reg)  //preseljeno diretkno iz Game.cpp
{
	std::string data = "";
	//lista komponenata

	if (reg.sprites.contains(e)) { data += "1"; }
	else { data += "0"; }
	if (reg.transforms.contains(e)) { data += "1"; }
	else { data += "0"; }
	if (reg.movement_comps.contains(e)) { data += "1"; }
	else { data += "0"; }
	if (reg.interaction_comps.contains(e)) { data += "1"; }
	else { data += "0"; }
	if (reg.interacter_comps.contains(e)) { data += "1"; }
	else { data += "0"; }
	if (reg.hitboxes.contains(e)) { data += "1"; }
	else { data += "0"; }

	data += "(";
	if (reg.sprites.contains(e))
	{
		data += reg.sprites[e].sprite.myFilename + ",";
		data += std::to_string(reg.sprites[e].pos.x) + "," + std::to_string(reg.sprites[e].pos.y) + ",";
	}
	data += ")";
	data += "(";
	if (reg.transforms.contains(e))
	{
		data += std::to_string(reg.transforms[e].pos.x) + "," + std::to_string(reg.transforms[e].pos.y) + ",";
		data += std::to_string(reg.transforms[e].vel.x) + "," + std::to_string(reg.transforms[e].vel.y) + ",";
		data += std::to_string(reg.transforms[e].spd.x) + "," + std::to_string(reg.transforms[e].spd.y) + ",";
	}
	data += ")";
	data += "(";
	if (reg.movement_comps.contains(e))
	{
		data += "HAS_MOVEMENT";
	}
	data += ")";

	data += "(";
	if (reg.interaction_comps.contains(e))
	{
		data += std::to_string(reg.interaction_comps[e].hitbox.getPosition().x) + ",";
		data += std::to_string(reg.interaction_comps[e].hitbox.getPosition().y) + ",";
		data += std::to_string(reg.interaction_comps[e].hitbox.getSize().x) + ",";
		data += std::to_string(reg.interaction_comps[e].hitbox.getSize().y) + ",";

		data += reg.interaction_comps[e].scriptId + ",";
	}
	data += ")";

	data += "(";
	if (reg.interacter_comps.contains(e))
	{
		data += std::to_string(reg.interacter_comps[e].hitbox.getPosition().x) + ",";
		data += std::to_string(reg.interacter_comps[e].hitbox.getPosition().y) + ",";
		data += std::to_string(reg.interacter_comps[e].hitbox.getSize().x) + ",";
		data += std::to_string(reg.interacter_comps[e].hitbox.getSize().y) + ",";

		data += std::to_string(reg.interacter_comps[e].posOffset.x) + ",";
		data += std::to_string(reg.interacter_comps[e].posOffset.y) + ",";
	}
	data += ")";

	data += "(";
	if (reg.hitboxes.contains(e))
	{
		data += std::to_string(reg.hitboxes[e].box.getPosition().x) + ",";
		data += std::to_string(reg.hitboxes[e].box.getPosition().y) + ",";
		data += std::to_string(reg.hitboxes[e].box.getSize().x) + ",";
		data += std::to_string(reg.hitboxes[e].box.getSize().y) + ",";

		data += std::to_string(reg.hitboxes[e].posOffset.x) + ",";
		data += std::to_string(reg.hitboxes[e].posOffset.y) + ",";

		data += std::to_string(reg.hitboxes[e].solid) + ",";
	}
	data += ")";

	return data;
}


void Room::loadFromFile(std::string file)
{
	std::cout << "WIP: funcionality for loading the room from " << file << "\n";
}

void Room::entityFromString(std::string data) //Preseljeno ovde pravo iz Game.cpp
{
	entity e = room_createEntity();
	int validArgs = 1;
	std::vector<std::string> vec = splitStringToEntityData(data);
	std::string component_list = vec[0];

	if (component_list[0] == '1')
	{
		//ima sprite
		std::vector<std::string> spriteArgs = splitStringToArgs(vec[validArgs]);

		m_registry.sprites[e] = spriteComponent
		{
			{std::stof(spriteArgs[0]),std::stof(spriteArgs[1])},
			errorSprite
			//TODO: citav sistem da mogu pristupiti spriteu iz jednog stringa.
		};
		validArgs++;
	}

	if (component_list[1] == '1')
	{
		//ima transform (sto mora)
		std::vector<std::string> transArgs = splitStringToArgs(vec[validArgs]);

		m_registry.transforms[e] = transformComponent
		{
			{std::stof(transArgs[0]),std::stof(transArgs[1])},
			{std::stof(transArgs[2]),std::stof(transArgs[3])},
			{std::stof(transArgs[4]),std::stof(transArgs[5])}
		};
		validArgs++;
	}
	if (component_list[2] == '1')
	{
		//ima movement
		m_registry.movement_comps[e] = movement_component{};
	}
	if (component_list[3] == '1')
	{
		//ima interactable
		std::vector<std::string> interactionArgs = splitStringToArgs(vec[validArgs]);
		sf::RectangleShape hitbox;
		hitbox.setPosition({ std::stof(interactionArgs[0]),std::stof(interactionArgs[1]) });
		hitbox.setSize({ std::stof(interactionArgs[2]), std::stof(interactionArgs[3]) });
		hitbox.setFillColor(sf::Color::Transparent);
		hitbox.setOutlineColor(sf::Color::Magenta);
		hitbox.setOutlineThickness(2.f);
		m_registry.interaction_comps[e] = interactionComponent
		{
			hitbox,
			interactionArgs[4]
		};

		validArgs++;
	}
	if (component_list[4] == '1')
	{
		//ima interacter
		std::vector<std::string> interacterArgs = splitStringToArgs(vec[validArgs]);
		sf::RectangleShape hitbox;
		hitbox.setPosition({ std::stof(interacterArgs[0]),std::stof(interacterArgs[1]) });
		hitbox.setSize({ std::stof(interacterArgs[2]), std::stof(interacterArgs[3]) });
		hitbox.setFillColor(sf::Color::Transparent);
		hitbox.setOutlineColor(sf::Color::Green);
		hitbox.setOutlineThickness(2.f);
		m_registry.interacter_comps[e] = interacterComponent
		{
			hitbox,
			{std::stof(interacterArgs[4]), std::stof(interacterArgs[5])}
		};

		validArgs++;
	}
	if (component_list[5] == 1)
	{
		//ima hitbox
		std::vector<std::string> hitboxArgs = splitStringToArgs(vec[validArgs]);
		sf::RectangleShape hitbox;
		hitbox.setPosition({ std::stof(hitboxArgs[0]),std::stof(hitboxArgs[1]) });
		hitbox.setSize({ std::stof(hitboxArgs[2]), std::stof(hitboxArgs[3]) });
		hitbox.setFillColor(sf::Color::Transparent);
		hitbox.setOutlineColor(sf::Color::Green);
		hitbox.setOutlineThickness(2.f);

		m_registry.hitboxes[e] = hitboxComponent
		{
			hitbox,
			{ std::stof(hitboxArgs[4]), std::stof(hitboxArgs[5]) },
			(hitboxArgs[6] == "1")
		};

		validArgs++;
	}
}


void Room::clear()
{
	std::cout << "Cleared room!... Actually, nevermind. That's not implemented yet. Sorry.\n";
}
