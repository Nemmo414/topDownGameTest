#include "RoomEditor.h"

RoomEditor::RoomEditor(Global* g, sf::Font* f)
{
	global = g;
	m_font = f;
	m_room = nullptr;

	m_addingObject = false;

	debug_sprite = Sprite({ 0,0 }, { 0,0 }, 0.f, "Resources/Textures/fat_tree_test.png", "Fat", { 64, 64 }, { 1,1 }, false);
	m_loadedSprites.push_back(debug_sprite);
	s = SpritePreviewHUD({0,0}, "Fat", &m_loadedSprites.back(), m_font);
	m_SpriteList.push_back(s);

	//-----------OSNOVNI OBJEKTI
	m_mouseCoordText.setCharacterSize(24);
	m_mouseCoordText.setFont(*m_font);
	m_mouseCoordText.setFillColorText(sf::Color(255, 255, 255, 200));
	m_mouseCoordText.m_hasRect = false;
	m_mouseCoordText.m_clickable = false;
	// push back na dnu


	m_objectAddingBorder.setFillColorShape(sf::Color::Transparent);
	m_objectAddingBorder.setOutlineColorShape(sf::Color::Transparent);
	m_objectAddingBorder.setOutlineThicknessShape(2.f);
	m_objectAddingBorder.setPositionShape({ 0,0 });
	m_objectAddingBorder.m_hasText = false;
	m_objectAddingBorder.m_clickable = false;
	m_HUD.push_back(&m_objectAddingBorder);



	//--------------POZADINE
	_topHudBG.m_hasText = false;
	_topHudBG.setFillColorShape(EDITOR_HUD_BG_COLOR);
	_topHudBG.setOutlineColorShape(sf::Color::Black);
	_topHudBG.setOutlineThicknessShape(3.5);
	_topHudBG.setPositionShape({ 0,0 });
	//_topHudBG.setSize({ global->windowSize.x, 150 }); // TODO: popraviti sveukupno global window size
	_topHudBG.setSize({ 1280, 110 });
	m_HUD.push_back(&_topHudBG);

	_sideHudBG.m_hasText = false;
	_sideHudBG.setFillColorShape(EDITOR_HUD_BG_COLOR);
	_sideHudBG.setOutlineColorShape(sf::Color::Black);
	_sideHudBG.setOutlineThicknessShape(0);
	_sideHudBG.setPositionShape({ 1070,0 });
	_sideHudBG.setSize({210,720});
	m_HUD.push_back(&_sideHudBG);



	//---------------SAVE & LOAD DUGMICI
	_saveButton.setFillColorShape(sf::Color(140, 185, 194));
	_saveButton.setSize({ 64, 32 });
	_saveButton.setPositionShape({24, 24});

	_saveButton.m_events = { EditorHUDEvents::SaveRoom };
	_saveButton.m_clickable = true;
	
	_saveButton.setString("Save");
	_saveButton.setCharacterSize(21);
	_saveButton.setFont(*m_font);
	_saveButton.setFillColorText(sf::Color::Black);
	_saveButton.setPositionText({ _saveButton.getPositionShape().x + 4, _saveButton.getPositionShape().y + 4 });
	m_HUD.push_back(&_saveButton);

	_loadButton.setFillColorShape(sf::Color(140, 185, 194));
	_loadButton.setSize({ 64, 32 });
	_loadButton.setPositionShape({ 24, 60 });

	_loadButton.m_events = { EditorHUDEvents::LoadRoom };
	_loadButton.m_clickable = true;

	_loadButton.setString("Load");
	_loadButton.setCharacterSize(21);
	_loadButton.setFont(*m_font);
	_loadButton.setFillColorText(sf::Color::Black);
	_loadButton.setPositionText({ _loadButton.getPositionShape().x + 4, _loadButton.getPositionShape().y + 4 });
	m_HUD.push_back(&_loadButton);



	//--------------OBJECT MODE DUGMICI
	_newEntityButton.setFillColorShape(sf::Color(255, 255, 102));
	_newEntityButton.setSize({136,64});
	_newEntityButton.setPositionShape({128,24});

	_newEntityButton.setString("New entity");
	_newEntityButton.setCharacterSize(20);
	_newEntityButton.setFont(*m_font);
	_newEntityButton.setFillColorText(sf::Color(128, 43, 0));
	_newEntityButton.setPositionText({ _newEntityButton.getPositionShape().x + 4, _newEntityButton.getPositionShape().y + 18 });
	
	_newEntityButton.m_events = { EditorHUDEvents::SetModeToWall };
	m_HUD.push_back(&_newEntityButton);


	_interModeButton.setFillColorShape(sf::Color(102, 255, 204));
	_interModeButton.setSize({ 136,64 });
	_interModeButton.setPositionShape({ 300,24 });

	_interModeButton.setString("Interactable");
	_interModeButton.setCharacterSize(21);
	_interModeButton.setFont(*m_font);
	_interModeButton.setFillColorText(sf::Color(164, 43, 0));
	_interModeButton.setPositionText({ _interModeButton.getPositionShape().x + 1, _interModeButton.getPositionShape().y + 16 });
	
	_interModeButton.m_events = { EditorHUDEvents::SetModeToInter };
	m_HUD.push_back(&_interModeButton);

	_dynaModeButton.setFillColorShape(sf::Color(102, 153, 255));
	_dynaModeButton.setSize({ 142,64 });
	_dynaModeButton.setPositionShape({ 472,24 });

	_dynaModeButton.setString("Dynamic obj.");
	_dynaModeButton.setCharacterSize(21);
	_dynaModeButton.setFont(*m_font);
	_dynaModeButton.setFillColorText(sf::Color(164, 43, 0));
	_dynaModeButton.setPositionText({ _dynaModeButton.getPositionShape().x + 1, _dynaModeButton.getPositionShape().y + 16 });
	
	_dynaModeButton.m_events = { EditorHUDEvents::SetModeToDyna };
	m_HUD.push_back(&_dynaModeButton);



	//----------SIDE HUD STVARI
	_addSpriteButton.setFillColorShape(sf::Color(102, 153, 255));
	_addSpriteButton.setSize({ 128,48 });
	_addSpriteButton.setPositionShape({ 1110,24 });

	_addSpriteButton.setString("New sprite");
	_addSpriteButton.setCharacterSize(21);
	_addSpriteButton.setFont(*m_font);
	_addSpriteButton.setFillColorText(sf::Color(164, 43, 0));
	_addSpriteButton.setPositionText({ _addSpriteButton.getPositionShape().x + 4, _addSpriteButton.getPositionShape().y + 8 });

	_addSpriteButton.m_events = { EditorHUDEvents::AddSprite };
	m_HUD.push_back(&_addSpriteButton);


	m_HUD.push_back(&m_mouseCoordText);
}

void RoomEditor::setGlobalPointer(Global* g)
{
	global = g;
}


sf::Vector2f RoomEditor::getViewPosition()
{
	return m_viewPosition;
}

std::vector<EditorHUDItem*>* RoomEditor::getHUD()
{
	return &m_HUD;
}

sf::Vector2f RoomEditor::getRoomSize()
{
	return m_room->m_size;
}

void RoomEditor::drawHUD(sf::RenderWindow* window)
{
	for (int i = 0; i < m_HUD.size(); i++)
	{
		//window->draw(*m_HUD[i]);
		//m_HUD[i]->draw(window);
		if (m_HUD[i]->m_hasRect)
		{
			window->draw(m_HUD.at(i)->m_rect);
		}
		if (m_HUD[i]->m_hasText)
		{
			window->draw(m_HUD.at(i)->m_text);
		}
	}
	//std::cout << "Sprite previews: " << m_SpriteList.size() << "\n";
	for (int i = m_spriteListIndex; (i < m_spriteListIndex + 8) and (i < m_SpriteList.size()); i++)
	{
		m_SpriteList.at(i).setPosition({ 1110.f, 74.f + (i * 32)});
		//m_SpriteList.at(i).refresh();
		window->draw(m_SpriteList.at(i).m_rect);
		//std::cout << "DREW RECT\n";
		window->draw(m_SpriteList.at(i).m_image);
		//std::cout << "DREW IMAGE\n";
		window->draw(m_SpriteList.at(i).m_text);
		//std::cout << "DREW TEXT\n";
	}
}

void RoomEditor::updateAddingBorder(sf::Vector2i mouseCoordsVector, sf::RenderWindow* window)
{
	//sf::Vector2f floatCoords = { (float)mouseCoordsVector.x, (float)mouseCoordsVector.y };
	sf::Vector2f floatPosition = { (float)m_objectAddingBorder.getPositionShape().x, (float)m_objectAddingBorder.getPositionShape().y};
	
	m_objectAddingBorder.setSize(window->mapPixelToCoords(mouseCoordsVector) - floatPosition);
	
	//std::cout << "Border position and size: " << floatPosition.x << "/" << floatPosition.y << " , "
	//	<< m_objectAddingBorder.getSize().x << "/" << m_objectAddingBorder.getSize().y << "\n\n";
}

void RoomEditor::setRoomPosition(sf::Vector2f newPos)
{
	m_viewPosition = newPos;
}

void RoomEditor::updateMovement(float dt)
{
	m_horizontal = sf::Keyboard::isKeyPressed(sf::Keyboard::Right) - sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
	m_vertical = sf::Keyboard::isKeyPressed(sf::Keyboard::Down) - sf::Keyboard::isKeyPressed(sf::Keyboard::Up);

	m_viewPosition += {m_horizontal* m_scrollSpeed* dt, m_vertical* m_scrollSpeed* dt};
}

void RoomEditor::saveRoom(std::string filename)
{
	if (getExtension(filename) == ROOM_FILE_EXTENSION)
	{
		m_room->saveToFile(filename, m_room->m_registry);
		std::cout << "\n\nSAVED ROOM: " << m_room->name << " TO FILE: " << filename << "\n\n";
	}
	else
	{
		std::cout << "\n\nERROR: INVALID FILE EXTENSION [" << getExtension(filename) << "], EXPECTED: " << ROOM_FILE_EXTENSION << ".\n";
	}
}

void RoomEditor::loadRoom(std::string filename)
{
	std::cout << "\nATTEMPTING TO LOAD ROOM FROM FILE: " << filename << "\n";
	if (getExtension(filename) == ROOM_FILE_EXTENSION)
	{
		m_room->clear();
		m_room->loadFromFile(filename);
		std::cout << "\n\LOADED ROOM: " << m_room->name << " FROM FILE: " << filename << "\n\n";
	}
	else
	{
		std::cout << "\n\nERROR: INVALID FILE EXTENSION [" << getExtension(filename) << "], EXPECTED: " << ROOM_FILE_EXTENSION << ".\n";
	}
}

void RoomEditor::setFont(sf::Font& f1)
{
	m_font = &f1;
	m_mouseCoordText.setFont(*m_font);
}

Room* RoomEditor::getRoom()
{
	return m_room;
}

void RoomEditor::setRoomPtr(Room* r)
{
	m_room = r;
}

void RoomEditor::addWall(sf::Vector2f size, sf::Vector2f pos, sf::Color c)
{
	//Wall* w = new Wall(size, pos, c);
	//Wall w(size, pos, sf::Color::White); //TODO: boja
	//m_room->walls.push_back(w);
}

void RoomEditor::addInteractable(sf::Vector2f Pos, sf::Vector2f Size, sf::Color Color, std::string fname, std::string spriteFname, sf::Vector2f spritePos, sf::Vector2f spriteSize, sf::Vector2f spriteSheetPos, sf::Vector2f spriteScale, int spriteFps, bool is3D)
{
	//Interactable i(Pos, Size, Color, fname, spriteFname, spritePos, spriteSize, spriteSheetPos, spriteScale, spriteFps, is3D);
	//m_room->interactables.push_back(i);
}

std::vector<SpritePreviewHUD>* RoomEditor::getSpritePreviews()
{
	return &m_SpriteList;
}

void RoomEditor::addSprite(Sprite s)
{
	m_loadedSprites.push_back(s);
	//m_SpriteList.push_back(SpritePreviewHUD({0,0}, s.myName, &m_loadedSprites.back(), m_font));
	SpritePreviewHUD sph({ 0,0 }, s.myName, &m_loadedSprites.back(), m_font);
	m_SpriteList.push_back(sph);
	//sph.refresh();
}

void RoomEditor::saveSprites(std::string filename)
{
	std::cout << "\nSAVING SPRITES...\n";
	std::ofstream myFile(filename);
	for (int i = 0; i < m_loadedSprites.size(); i++)
	{
		myFile << m_loadedSprites[i].spriteDataToString() + "\n";
	}
	std::cout << "Saved " << m_loadedSprites.size() << " sprites.\n";
}

void RoomEditor::loadSprites(std::string filename)
{
	m_loadedSprites.clear();
	m_SpriteList.clear();

	if (file_exists(filename))
	{
		std::cout << "Number of loaded sprites: " << m_loadedSprites.size() << "\n";
		std::cout << "\nLOADING SPRITES...\n";
		std::ifstream myFile(filename);
		std::string text;
		std::vector<std::string> content;
		while (std::getline(myFile, text))
		{
			content.push_back(text);
		}
		for (int i = 0; i < content.size(); i++)
		{
			addSprite(Sprite(content[i]));
		}
		std::cout << "Loaded " << m_loadedSprites.size() << " sprites.\n";
	}
	else
	{
		std::cout << "No valid sprite list file found at " + filename + ", are you sure such a file exists?\n";
		addSprite(debug_sprite);
	}

}
