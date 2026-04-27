#pragma once
#include <SFML/Graphics.hpp>
#include "EditorHUDItem.h"
#include "AddCompHUDItem.h"
#include "Room.h"
#include "Global.h"
#include "SpritePreviewHUD.h"
#include "Consts.h"

class RoomEditorECS
{
private:
	Room* m_room;
	Global* global;

	float m_scrollSpeed = 500.f;
	int m_horizontal = 0;
	int m_vertical = 0;
	sf::Font* m_font = nullptr;
	sf::Vector2f m_viewPosition;
	std::vector<Sprite> m_loadedSprites;
	std::vector<SpritePreviewHUD> m_SpriteList;
	int m_spriteListIndex = 0;


public:
	std::vector<EditorHUDItem*> editorHUD;

	static enum TypeAdded
	{
		_Wall = 0,
		_Interactable = 1,
		_Dynamic = 2
	};

	int currentType = TypeAdded::_Wall;

	static enum MouseEvents
	{
		_None,
		_AddingObject,
		_Edit
	};

	int currentMouseEvent = MouseEvents::_AddingObject;

	bool m_windowActive = true;

	bool m_addingObject;
	bool m_leftMouseReady = false;
	bool m_rightMouseReady = false;
	bool m_mouseCoordsGlobal = false;

	SpritePreviewHUD s;

	Sprite debug_sprite;

	EditorHUDItem HUD_workspace; //default objekat, uvek active, za parentless hud iteme.
	EditorHUDItem HUD_topBG;
	EditorHUDItem HUD_sideBG;

	EditorHUDItem HUD_saveButton;
	EditorHUDItem HUD_loadButton;

	EditorHUDItem HUD_newEntityButton;

	EditorHUDItem _addSpriteButton;

	EditorHUDItem HUD_mouseCoordText;
	EditorHUDItem m_objectAddingBorder;

	EditorHUDItem HUD_entityMakerParent;
	EditorHUDItem HUD_entityMakerBackground;
	EditorHUDItem HUD_entityMakerTopBG;
	EditorHUDItem HUD_entityMakerCloseBttn;
	EditorHUDItem HUD_entityMakerComponentAdder;
	EditorHUDItem HUD_entityMakerComponentRemover;
	EditorHUDItem HUD_entityMakerConceptDescription;
	EditorHUDItem HUD_entityMakerComponentList;
	EditorHUDItem HUD_entityMakerComponentListBG;
	AddCompHUDItem HUD_compPickerSprite;
	AddCompHUDItem HUD_compPickerTrans;
	AddCompHUDItem HUD_compPickerInter;
	AddCompHUDItem HUD_compPickerMovement;
	AddCompHUDItem HUD_compPickerInterer;
	AddCompHUDItem HUD_compPickerMove;
	AddCompHUDItem HUD_compPickerHBox;
	EditorHUDItem HUD_compPickerCancel;
	EditorHUDItem HUD_testTextInputField;

	sf::Vector2f getViewPosition();

	sf::Vector2f getRoomSize();

	std::vector<EditorHUDItem*>* getHUD();
	std::vector<SpritePreviewHUD>* getSpritePreviews();

	bool entityConceptHasSprite = false;
	bool entityConceptHasTransform = false;
	bool entityConceptHasMovement = false;
	bool entityConceptHasInteraction = false;
	bool entityConceptHasInteracter = false;
	bool entityConceptHasHitbox = false;

	bool compPickerState = ADDING_COMPONENT;


	void saveRoom(std::string filename);
	void saveSprites(std::string filename);
	void loadRoom(std::string filename);
	void loadSprites(std::string filename);

	void addSprite(Sprite s);

	void prep(Global* g, sf::Font* f);
	void setRoomPtr(Room* r);

	void updateMovementInEditor(float dt);
	void updateAddingBorder(sf::Vector2i mouseCoordsVector, sf::RenderWindow* window);
	void handleMouseClick();

	void render(sf::RenderWindow* window);

	void e_openEMaker();
	void e_closeEMaker();
	void e_closeParent(int id);
	void e_openChild(int id);

};

