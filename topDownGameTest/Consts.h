#pragma once
#include <string>
#include <SFML/Graphics.hpp>

const std::string ROOM_FILE_EXTENSION = ".txt";
const std::string SPRITE_FILE_EXTENSION = ".spr";
const std::string SPRITE_LIST_FILE_EXTENSION = ".sprl";

const sf::Color EDITOR_HUD_BG_COLOR = sf::Color(51, 0, 153);

const enum EditorHUDEvents
{
	None,
	SaveRoom,
	LoadRoom,
	CloseParent,
	OpenChild,
	SetCompAdding,
	SetCompRemoval,
	AddOrRemoveMyComponent,
	ActivateTextbox,
	SetModeToWall,
	SetModeToInter,
	SetModeToDyna,
	AddSprite
};

const enum ComponentTypes
{
	SpriteComponent,
	TransformComponent,
	MovementComponent,
	InteractionComponent,
	InteracterComponent,
	HitboxComponent
};

const bool ADDING_COMPONENT = true;
const bool REMOVING_COMPONENT = false;