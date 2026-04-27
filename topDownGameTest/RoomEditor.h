#pragma once
#include "Room.h"
#include "Consts.h"
#include "Global.h"
#include "EditorHUDItem.h"
#include "SpritePreviewHUD.h"

class RoomEditor
{
private:
	float m_scrollSpeed = 500.f;
	int m_horizontal = 0;
	int m_vertical = 0;

	sf::Font* m_font = nullptr;
	sf::Vector2f m_viewPosition;
	std::vector<EditorHUDItem*> m_HUD;
	std::vector<Sprite> m_loadedSprites;
	std::vector<SpritePreviewHUD> m_SpriteList;
	int m_spriteListIndex = 0;
	Global* global;
	Room* m_room;

public:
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

	EditorHUDItem _topHudBG;
	EditorHUDItem _sideHudBG;

	EditorHUDItem _saveButton;
	EditorHUDItem _loadButton;

	EditorHUDItem _newEntityButton;
	EditorHUDItem _interModeButton;
	EditorHUDItem _dynaModeButton;

	EditorHUDItem _addSpriteButton;

	EditorHUDItem m_mouseCoordText;
	EditorHUDItem m_objectAddingBorder;



	RoomEditor(Global* g, sf::Font* f);
	void setGlobalPointer(Global* g);

	sf::Vector2f getViewPosition();
	sf::Vector2f getRoomSize();
	std::vector<EditorHUDItem*>* getHUD();
	std::vector<SpritePreviewHUD>* getSpritePreviews();
	void drawHUD(sf::RenderWindow* window);
	void updateAddingBorder(sf::Vector2i mouseCoordsVector, sf::RenderWindow* window);
	void updateMovement(float dt);

	Room* getRoom();
	void setRoomPtr(Room* r);
	void setRoomPosition(sf::Vector2f newPos);
	void saveRoom(std::string filename);
	void saveSprites(std::string filename);
	void loadSprites(std::string filename);
	void loadRoom(std::string filename);
	void setFont(sf::Font& f1);

	void addWall(sf::Vector2f size, sf::Vector2f pos, sf::Color c);
	void addInteractable(sf::Vector2f Pos, sf::Vector2f Size, sf::Color Color, std::string fname,
		std::string spriteFname, sf::Vector2f spritePos, sf::Vector2f spriteSize, sf::Vector2f spriteSheetPos,
		sf::Vector2f spriteScale, int spriteFps, bool is3D);

	void addSprite(Sprite s);
};

