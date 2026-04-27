#include "RoomEditorECS.h"

sf::Vector2f RoomEditorECS::getViewPosition()
{
	return m_viewPosition;
}

sf::Vector2f RoomEditorECS::getRoomSize()
{
	return m_room->m_size; //TODO: popraviti nekad kad m_room bude assignovan
}

void RoomEditorECS::prep(Global* g, sf::Font* f)
{
	global = g;
	m_font = f;
	m_room = nullptr;

	//-----------Workspace (default parent)---
	HUD_workspace.m_active = true;
	HUD_workspace.m_hasRect = false;
	HUD_workspace.m_hasText = false;

	//-----------Mouse HUD---------------
	HUD_mouseCoordText.setCharacterSize(24);
	HUD_mouseCoordText.setFont(*m_font);
	HUD_mouseCoordText.setFillColorText(sf::Color(255, 255, 255, 200));
	HUD_mouseCoordText.m_hasRect = false;
	HUD_mouseCoordText.m_clickable = false;
	// push back na dnu da bi se renderovao iznad ostalih

	m_objectAddingBorder.setFillColorShape(sf::Color::Transparent);
	m_objectAddingBorder.setOutlineColorShape(sf::Color::Transparent);
	m_objectAddingBorder.setOutlineThicknessShape(2.f);
	m_objectAddingBorder.setPositionShape({ 0,0 });
	m_objectAddingBorder.m_hasText = false;
	m_objectAddingBorder.m_clickable = false;
	editorHUD.push_back(&m_objectAddingBorder);

	//-----------Pozadina----------------
	HUD_topBG.m_clickable = true;
	HUD_topBG.m_hasRect = true;
	HUD_topBG.m_hasText = false;
	HUD_topBG.setSize({ 1280, 100 });
	HUD_topBG.setOutlineColorShape(sf::Color::Black);
	HUD_topBG.setFillColorShape(EDITOR_HUD_BG_COLOR);
	editorHUD.push_back(&HUD_topBG);

	HUD_sideBG.m_clickable = true;
	HUD_sideBG.m_hasRect = true;
	HUD_sideBG.m_hasText = false;
	HUD_sideBG.setSize({ 120, 720 });
	HUD_sideBG.setPositionShape({ 1160,0 });
	HUD_sideBG.setOutlineColorShape(sf::Color::Black);
	HUD_sideBG.setFillColorShape(EDITOR_HUD_BG_COLOR);
	editorHUD.push_back(&HUD_sideBG);

	//---------Save i load---------
	//TODO: Kad dodam novu serijalizaciju dodati ovo
	HUD_saveButton.setFont(*m_font);
	HUD_saveButton.m_events = { EditorHUDEvents::SaveRoom };
	HUD_saveButton.setDefaultButtonStats({ 32, 15 }, 21, "Save", {64, 32});
	HUD_saveButton.setFillColorShape(sf::Color(120,120,120));
	editorHUD.push_back(&HUD_saveButton);

	HUD_loadButton.setFont(*m_font);
	HUD_loadButton.m_events = { EditorHUDEvents::LoadRoom };
	HUD_loadButton.setDefaultButtonStats({ 32, 53 }, 21, "Load", { 64, 32 });
	HUD_loadButton.setFillColorShape(sf::Color(120, 120, 120));
	editorHUD.push_back(&HUD_loadButton);

	//---------Dodavanje objekata------
	HUD_newEntityButton.setFont(*m_font);
	
	HUD_newEntityButton.m_events = { EditorHUDEvents::OpenChild };
	HUD_newEntityButton.m_child = &HUD_entityMakerParent; //prava familija
	HUD_newEntityButton.setDefaultButtonStats({128,15}, 20, "New class");
	editorHUD.push_back(&HUD_newEntityButton);

	//-----------Entity Maker------------
	HUD_entityMakerBackground.m_active = true;

	HUD_entityMakerBackground.m_hasRect = true;
	HUD_entityMakerBackground.m_hasText = false;
	HUD_entityMakerBackground.setFillColorShape(sf::Color(200,100,100));
	HUD_entityMakerBackground.setSize({400,300});
	HUD_entityMakerBackground.setPositionShape({20, 400});
	HUD_entityMakerBackground.m_parent = &HUD_entityMakerParent;
	editorHUD.push_back(&HUD_entityMakerBackground);

	HUD_entityMakerTopBG.setFillColorShape(sf::Color(200, 200, 200));
	HUD_entityMakerTopBG.setSize({ 400,40 });
	HUD_entityMakerTopBG.setPositionShape({ 20, 360 });	
	HUD_entityMakerTopBG.setString("Entity Maker");
	HUD_entityMakerTopBG.setFont(*m_font);
	HUD_entityMakerTopBG.setCharacterSize(24);
	HUD_entityMakerTopBG.setPositionText({30,365});
	HUD_entityMakerTopBG.m_parent = &HUD_entityMakerParent;
	editorHUD.push_back(&HUD_entityMakerTopBG);

	HUD_entityMakerCloseBttn.setSize({20,20});
	HUD_entityMakerCloseBttn.setPositionShape({390,370});
	HUD_entityMakerCloseBttn.setFillColorShape(sf::Color(200, 30, 30));
	HUD_entityMakerCloseBttn.setFont(*m_font);
	HUD_entityMakerCloseBttn.setFillColorText(sf::Color(10, 10, 10));
	HUD_entityMakerCloseBttn.setPositionText({394,368}); //veoma specifican broj, mozda ce praviti probleme
	HUD_entityMakerCloseBttn.setCharacterSize(20);
	HUD_entityMakerCloseBttn.setString("X");
	HUD_entityMakerCloseBttn.m_events = { EditorHUDEvents::CloseParent };
	HUD_entityMakerCloseBttn.m_parent = &HUD_entityMakerParent;
	editorHUD.push_back(&HUD_entityMakerCloseBttn);

	
	HUD_entityMakerComponentAdder.setFont(*m_font);
	HUD_entityMakerComponentAdder.m_events = { EditorHUDEvents::OpenChild, EditorHUDEvents::SetCompAdding };
	HUD_entityMakerComponentAdder.m_parent = &HUD_entityMakerParent;
	HUD_entityMakerComponentAdder.m_child = &HUD_entityMakerComponentList;
	HUD_entityMakerComponentAdder.setDefaultButtonStats({25, 405}, 18, "Add component");
	editorHUD.push_back(&HUD_entityMakerComponentAdder);

	HUD_entityMakerComponentRemover.setFont(*m_font);
	HUD_entityMakerComponentRemover.m_events = { EditorHUDEvents::OpenChild, EditorHUDEvents::SetCompRemoval };
	HUD_entityMakerComponentRemover.m_parent = &HUD_entityMakerParent;
	HUD_entityMakerComponentRemover.m_child = &HUD_entityMakerComponentList;
	HUD_entityMakerComponentRemover.setDefaultButtonStats({ 25, 435 }, 18, "Remove component");
	editorHUD.push_back(&HUD_entityMakerComponentRemover);

	HUD_entityMakerConceptDescription.m_hasRect = false;
	HUD_entityMakerConceptDescription.m_hasText = true;
	HUD_entityMakerConceptDescription.m_parent = &HUD_entityMakerParent;
	HUD_entityMakerConceptDescription.setFont(*m_font);
	HUD_entityMakerConceptDescription.setCharacterSize(20);
	HUD_entityMakerConceptDescription.setPositionText({25, 465});
	HUD_entityMakerConceptDescription.setString("Sprite: 0\nTransform: 0\n");
	editorHUD.push_back(&HUD_entityMakerConceptDescription);


	HUD_entityMakerComponentList.m_hasRect = false;
	HUD_entityMakerComponentList.m_hasText = false;
	HUD_entityMakerComponentList.m_active = false;
	HUD_entityMakerComponentList.m_inseparableFromParent = false;
	HUD_entityMakerComponentList.m_parent = &HUD_entityMakerParent;
	editorHUD.push_back(&HUD_entityMakerComponentList);

	HUD_entityMakerComponentListBG.m_parent = &HUD_entityMakerComponentList;
	HUD_entityMakerComponentListBG.m_hasText = true;
	HUD_entityMakerComponentListBG.setSize({164,372});
	HUD_entityMakerComponentListBG.setPositionShape({500,200});
	HUD_entityMakerComponentListBG.setFillColorShape(sf::Color(200,200,255));
	HUD_entityMakerComponentListBG.setFont(*m_font);
	HUD_entityMakerComponentListBG.setCharacterSize(22);
	HUD_entityMakerComponentListBG.setFillColorText(sf::Color::White);
	HUD_entityMakerComponentListBG.setPositionText(505, 205);
	HUD_entityMakerComponentListBG.setString("Select a type \nof component \nto add:");
	editorHUD.push_back(&HUD_entityMakerComponentListBG);

	//505, 292
	HUD_compPickerSprite.setFont(*m_font);
	HUD_compPickerSprite.m_parent = &HUD_entityMakerComponentList;
	HUD_compPickerSprite.m_events = { EditorHUDEvents::AddOrRemoveMyComponent }; // TODO: svim ovim dati event - neka bude univerzalan [GOTOVO]
	HUD_compPickerSprite.setDefaultButtonStats({ 505, 292 }, 24, "Sprite", {150, 36});
	HUD_compPickerSprite.m_componentTypeID = ComponentTypes::SpriteComponent;
	editorHUD.push_back(&HUD_compPickerSprite);

	HUD_compPickerTrans.setFont(*m_font);
	HUD_compPickerTrans.m_parent = &HUD_entityMakerComponentList;
	HUD_compPickerTrans.m_events = { EditorHUDEvents::AddOrRemoveMyComponent };
	HUD_compPickerTrans.setDefaultButtonStats({ 505, 332 }, 24, "Transform", { 150, 36 });
	HUD_compPickerTrans.m_componentTypeID = ComponentTypes::TransformComponent;
	editorHUD.push_back(&HUD_compPickerTrans);

	HUD_compPickerMovement.setFont(*m_font);
	HUD_compPickerMovement.m_parent = &HUD_entityMakerComponentList;
	HUD_compPickerMovement.m_events = { EditorHUDEvents::AddOrRemoveMyComponent };
	HUD_compPickerMovement.setDefaultButtonStats({ 505, 372 }, 23, "Movement", { 150, 36 });
	HUD_compPickerMovement.m_componentTypeID = ComponentTypes::MovementComponent;
	editorHUD.push_back(&HUD_compPickerMovement);

	HUD_compPickerInter.setFont(*m_font);
	HUD_compPickerInter.m_parent = &HUD_entityMakerComponentList;
	HUD_compPickerInter.m_events = { EditorHUDEvents::AddOrRemoveMyComponent };
	HUD_compPickerInter.setDefaultButtonStats({ 505, 412 }, 23, "Interaction", { 150, 36 });
	HUD_compPickerInter.m_componentTypeID = ComponentTypes::InteractionComponent;
	editorHUD.push_back(&HUD_compPickerInter);

	HUD_compPickerInterer.setFont(*m_font);
	HUD_compPickerInterer.m_parent = &HUD_entityMakerComponentList;
	HUD_compPickerInterer.m_events = { EditorHUDEvents::AddOrRemoveMyComponent };
	HUD_compPickerInterer.setDefaultButtonStats({ 505, 452 }, 23, "Interacter", { 150, 36 });
	HUD_compPickerInterer.m_componentTypeID = ComponentTypes::InteracterComponent;
	editorHUD.push_back(&HUD_compPickerInterer);

	HUD_compPickerHBox.setFont(*m_font);
	HUD_compPickerHBox.m_parent = &HUD_entityMakerComponentList;
	HUD_compPickerHBox.m_events = { EditorHUDEvents::AddOrRemoveMyComponent };
	HUD_compPickerHBox.setDefaultButtonStats({ 505, 492 }, 23, "Hitbox", { 150, 36 });
	HUD_compPickerHBox.m_componentTypeID = ComponentTypes::HitboxComponent;
	editorHUD.push_back(&HUD_compPickerHBox);

	HUD_compPickerCancel.setFont(*m_font);
	HUD_compPickerCancel.m_parent = &HUD_entityMakerComponentList;
	HUD_compPickerCancel.m_events = { EditorHUDEvents::CloseParent };
	HUD_compPickerCancel.setDefaultButtonStats({ 505, 532 }, 23, "Cancel", { 150, 36 });
	HUD_compPickerCancel.setFillColorShape(sf::Color(255, 25, 25));
	editorHUD.push_back(&HUD_compPickerCancel);

	HUD_testTextInputField.setFont(*m_font);
	HUD_testTextInputField.setDefaultButtonStats({500 , 500}, 23, "Text here", {250, 50});
	HUD_testTextInputField.m_hasText = true;
	HUD_testTextInputField.setOutlineColorShape(sf::Color::White);
	HUD_testTextInputField.setOutlineThicknessShape(2.f);
	HUD_testTextInputField.setFillColorShape(sf::Color(20, 20, 20));
	HUD_testTextInputField.m_events = {EditorHUDEvents::ActivateTextbox};
	editorHUD.push_back(&HUD_testTextInputField);

	editorHUD.push_back(&HUD_mouseCoordText);
	//osnovni kod za usvajanje (da ne moram milion puta item.parent = workspace)
	for (int i = 0; i < editorHUD.size(); i++)
	{
		if (editorHUD.at(i)->m_parent == nullptr)
		{
			editorHUD.at(i)->m_parent = &HUD_workspace;
		}
	}

}

void RoomEditorECS::setRoomPtr(Room* r)
{
	m_room = r;
}

void RoomEditorECS::updateMovementInEditor(float dt)
{
	m_horizontal = sf::Keyboard::isKeyPressed(sf::Keyboard::Right) - sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
	m_vertical = sf::Keyboard::isKeyPressed(sf::Keyboard::Down) - sf::Keyboard::isKeyPressed(sf::Keyboard::Up);

	m_viewPosition += {m_horizontal* m_scrollSpeed* dt, m_vertical* m_scrollSpeed* dt};
}

void RoomEditorECS::updateAddingBorder(sf::Vector2i mouseCoordsVector, sf::RenderWindow* window)
{
	sf::Vector2f floatPosition = { (float)m_objectAddingBorder.getPositionShape().x, (float)m_objectAddingBorder.getPositionShape().y };

	m_objectAddingBorder.setSize(window->mapPixelToCoords(mouseCoordsVector) - floatPosition);

}

void RoomEditorECS::handleMouseClick()
{
	//TODO: implementirati sve ovo
}

std::vector<EditorHUDItem*>* RoomEditorECS::getHUD()
{
	return &editorHUD;
}

std::vector<SpritePreviewHUD>* RoomEditorECS::getSpritePreviews()
{
	return &m_SpriteList;
}

void RoomEditorECS::saveRoom(std::string filename)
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

void RoomEditorECS::saveSprites(std::string filename)
{
	std::cout << "\nSAVING SPRITES...\n";
	std::ofstream myFile(filename);
	for (int i = 0; i < m_loadedSprites.size(); i++)
	{
		myFile << m_loadedSprites[i].spriteDataToString() + "\n";
	}
	std::cout << "Saved " << m_loadedSprites.size() << " sprites.\n";
}

void RoomEditorECS::loadRoom(std::string filename)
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

void RoomEditorECS::loadSprites(std::string filename)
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

void RoomEditorECS::addSprite(Sprite s)
{
	m_loadedSprites.push_back(s);
	SpritePreviewHUD sph({ 0,0 }, s.myName, &m_loadedSprites.back(), m_font);
	m_SpriteList.push_back(sph);
}

void RoomEditorECS::render(sf::RenderWindow* window)
{
	//window->clear();
	for (int i = 0; i < editorHUD.size(); i++)
	{
		if (editorHUD.at(i)->m_inseparableFromParent)
		{
			editorHUD.at(i)->m_active = editorHUD.at(i)->m_parent->m_active;
		}
		else
		{
			if(editorHUD.at(i)->m_parent->m_active == false)
			{
				editorHUD.at(i)->m_active = false;
			}
		}
		
		//std::cout << "maker active: " << HUD_entityMakerParent.m_active << "\n";
		if (editorHUD.at(i)->m_active)
		{
			editorHUD.at(i)->draw(window); //TODO: potencijalan lagSpot
		}
	}
	//window->display();
}

void RoomEditorECS::e_openEMaker()
{
	HUD_entityMakerBackground.m_active = true;
	HUD_entityMakerCloseBttn.m_active = true;
	HUD_entityMakerTopBG.m_active = true;
}

void RoomEditorECS::e_closeEMaker()
{
	HUD_entityMakerBackground.m_active = false;
	HUD_entityMakerCloseBttn.m_active = false;
	HUD_entityMakerTopBG.m_active = false;
}

void RoomEditorECS::e_closeParent(int id)
{
	editorHUD.at(id)->m_parent->m_active = (editorHUD.at(id)->m_parent == &HUD_workspace);
	//std::cout << << "\n";
}

void RoomEditorECS::e_openChild(int id)
{
	editorHUD.at(id)->m_child->m_active = true;
}
