#pragma once
//#include "Wall.h"
//#include "Interactable.h"
//#include "DynamicObject.h"
#include "Textbox.h"
#include "Menu.h"
#include "Combatant.h";
#include "OverlayImage.h"
#include "RoomEditor.h"
#include "AdditionalFunctions.h"
#include "ECS.h"
#include "RoomEditorECS.h"
#include <SFML/Graphics.hpp>
#include <vector>
//#include <commdlg.h>
//#include <Windows.h> // ukaz

class Player;

class Game
{
public:
	enum States
	{
		MainMenu,
		Menus,
		Overworld,
		Combat,
		Editor,
		Last
	};
	int currentState = 1;

	int game_entityCount = 0;

	float dt = 0.0f;
	sf::Time deltaTIME;
	sf::Time elapsedTIME = sf::seconds(0);
	float totalTime = 0.0f;
	sf::Clock* clock;

	bool zReady = true;
	int attackerIndex = 0;

	bool menusOpen = false;

	Global* global;
	//RoomEditor* roomEditor;
	RoomEditorECS* roomEditor;

	EditorHUDItem* CurrentTextInputField = nullptr;

	bool everythingLoaded;

	//ovo kasnije u room
	/*
	std::vector<Wall>* walls;
	std::vector<Interactable>* interactables;
	std::vector<DynamicObject>* dynamicObjects;
	std::vector<OverlayImage> overlays;
	*/
	//Novo resenje:
	registry m_registry;
	transformSystem m_transformSystem;
	movementSystem m_movement;
	spriteSystem m_spriteSystem;
	interactionSystem m_interactionSystem;
	hitboxSystem m_hitboxSystem;

	entity game_createEntity();
	void addEmptyEntity();
	void deleteEntity(entity e);

	Sprite errorSprite;

	std::vector<Sprite*> spritesToDraw;
	std::vector<Sprite*> spritesToSort;
	std::vector<Sprite*> spritesNotToSort;
	std::vector<sf::Drawable*> otherShapesToDraw;
	void splitSprites(); //TODO: Spriteovi trajno nestaju kad izadju iz kamere [POPRAVLJENO?]
	void sortSprites();
	void draw2dSprites();
	void draw3dSprites();
	void drawOther();


	std::vector<Menu> menus;
	Textbox* textbox;
	sf::RenderWindow* window;
	//sf::WindowBase* windowBasePtr = window;
	sf::View camera;
	entity cameraTarget = 0;
	sf::Vector2f* windowSize = &global->windowSize;
	
	sf::Color testColor;
	sf::Font _font;
	//Sprite _errorSprite;

	std::vector<std::vector<Line>> listOfScripts;
	void addScript(std::string filename);
	void startScript(int index);
	void startScript(std::string filename);
	void loadScripts();
	void runUpdateScript(entity id);

	void addText(std::vector<std::string> add);
	void addText(std::string filename);
	void changeState(int state);
	void eventUpdate();
	void update(float dt);

	void updateMenus();
	void updateOverworld();
	void updateCombat();

	void updateRoomEditor(RoomEditorECS* r);
	void updateMouseInEditor(sf::Vector2i& mousePos);
	bool checkUIClick(sf::Vector2i& mousePos, std::vector<int>* event_ids, int* object_id);
	
	void runEditorEvent(int event_id, int object_id);

	//event functions:
	void e_saveRoom();
	void e_loadRoom();
	void e_createWall();
	void e_createInteractable();
	void e_addSprite();

	void waitUntilGainedFocus(sf::Window* window);

	//std::string openFile(const char* filter);
	//std::string entityDataToString(entity e, registry& reg);
	//void entityFromString(std::string data);

	void printData();

	std::vector<Combatant> playerTeam;
	std::vector<Combatant> enemyTeam;
};

