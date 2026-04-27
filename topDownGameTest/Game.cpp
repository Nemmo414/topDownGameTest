#include "Game.h"
#include "Player.h"


void Game::addScript(std::string filename)
{
    listOfScripts.push_back(textbox->fileToVector(filename));
}

void Game::addText(std::vector<std::string> add)
{
	for(int i = 0; i < add.size(); i++)
	textbox->addText(add[i]);
}

void Game::startScript(int index)
{
    std::cout << "called script at index " << index << "\n";

    textbox->linesToDisplay = listOfScripts[index];
    textbox->turnOn();
    textbox->nextText(); //upitno
}

void Game::startScript(std::string filename)
{
    listOfScripts.push_back(textbox->fileToVector(filename));
    startScript(listOfScripts.size() - 1);
}

void Game::loadScripts()
{
    everythingLoaded = false;
    /*
    for (int i = 0; i < interactables->size(); i++)
    {
        addScript(interactables->at(i).myfname); //ne znam bas sta je AT, mozda promeniti?
        std::cout << "Loaded script: " << interactables->at(i).myfname << "\n";
        interactables->at(i).scriptIndex = i;
    }
    //morace da se promeni kasnije kad menu sistem bude komplikovaniji
    for (int i = 0; i < menus.size(); i++)
    {
        for (int j = 0; j < menus[i].options.size(); j++)
        {
            addScript(menus[i].options[j].myEvent);
            menus[i].options[j].scriptIndex = i;
        }
    }
    */
    //TODO: sve.
    everythingLoaded = true;
}

void Game::sortSprites()
{
    if (spritesToSort.size() == 0)
    {
        return;
    }
    int minID = 0;
    for (int i = 0; i < spritesToSort.size() - 1; i++)
    {
        minID = i;
        for (int j = i + 1; j < spritesToSort.size(); j++)
        {
            if (spritesToSort[j]->getPosition().y + spritesToSort[j]->getSize().y < spritesToSort[minID]->getPosition().y + spritesToSort[minID]->getSize().y)
            {
                minID = j;
            }
        }

        //swap list[i] and list[minID]
        Sprite* temp = spritesToSort[i];
        spritesToSort[i] = spritesToSort[minID];
        spritesToSort[minID] = temp;
    }
}

void Game::splitSprites()
{
    spritesToSort.clear();
    spritesNotToSort.clear();
    for (int i = 0; i < spritesToDraw.size(); i++)
    {
        if (spritesToDraw[i]->fake3D == true)
        {
            spritesToSort.push_back(spritesToDraw[i]);
        }
        else
        {
            spritesNotToSort.push_back(spritesToDraw[i]);
        }
    }
    //std::cout << "Found " << spritesToSort.size() << " 3D sprites.\n";
    //std::cout << "Found " << spritesNotToSort.size() << " 2D sprites.\n";
    //std::cout << "TEMPORARY DEBUG TEST: the one 2D sprite is at: " << spritesNotToSort[0]->sprite.getPosition().x;
}

void Game::draw2dSprites()
{
    for (int i = 0; i < spritesNotToSort.size(); i++)
    {
        window->draw(spritesNotToSort.at(i)->sprite);
    }
}

entity Game::game_createEntity()
{
    game_entityCount++;
    entity e = game_entityCount;
    std::cout << "Created entity from GAME, index: " << e << ".\n";
    return e;
}

void Game::addEmptyEntity()
{
    entity e = game_createEntity();
    m_registry.transforms[e] = transformComponent
    {
        {0,0},
        {0,0}
    };
}

void Game::draw3dSprites()
{
    for (int i = 0; i < spritesToSort.size(); i++)
    {
        window->draw(spritesToSort.at(i)->sprite);
    }
}

void Game::deleteEntity(entity e)
{
    m_registry.transforms.erase(e);
    m_registry.sprites.erase(e);
    m_registry.hitboxes.erase(e);
    m_registry.interaction_comps.erase(e);
    m_registry.interacter_comps.erase(e);
    m_registry.movement_comps.erase(e);
    game_entityCount--;
}

void Game::drawOther()
{
    for (int i = 0; i < otherShapesToDraw.size(); i++)
    {
        window->draw(*otherShapesToDraw.at(i));
        //std::cout << "Drew other shape no. " << i + 1 << "\n";
    }
}

void Game::runEditorEvent(int event_id, int item_id)
{
    AddCompHUDItem* thing = nullptr;
    switch (event_id)
    {
    case EditorHUDEvents::None:
        std::cout << "nothing happened.\n";
        break;

    case EditorHUDEvents::SaveRoom:
        std::cout << "Room save event triggered...\n";
        e_saveRoom();
        break;
    case EditorHUDEvents::LoadRoom:
        std::cout << "Room load event triggered...\n";
        e_loadRoom();
        break;

    case EditorHUDEvents::CloseParent:
        std::cout << "Closing parent object of obj. of ID " << item_id << "\n";
        roomEditor->e_closeParent(item_id);
        break;
    case EditorHUDEvents::OpenChild:
        std::cout << "Opening child object of obj. of ID " << item_id << "\n";
        roomEditor->e_openChild(item_id);
        break;

    case EditorHUDEvents::SetCompAdding:
        std::cout << "Now adding components.\n";
        roomEditor->compPickerState = ADDING_COMPONENT;
        break;
    case EditorHUDEvents::SetCompRemoval:
        std::cout << "Now removing components.\n";
        roomEditor->compPickerState = REMOVING_COMPONENT;
        break;
    case EditorHUDEvents::AddOrRemoveMyComponent:
        //TODO: switch
        void* thing_ptr;
        thing_ptr = (roomEditor->getHUD()->at(item_id));
        thing = static_cast<AddCompHUDItem*>(thing_ptr);
        switch (thing->m_componentTypeID)
        {
        case ComponentTypes::SpriteComponent:
            roomEditor->entityConceptHasSprite = roomEditor->compPickerState;
            break;
        case ComponentTypes::TransformComponent:
            roomEditor->entityConceptHasTransform = roomEditor->compPickerState;
            break;
        case ComponentTypes::MovementComponent:
            roomEditor->entityConceptHasMovement = roomEditor->compPickerState;
            break;
        case ComponentTypes::InteractionComponent:
            roomEditor->entityConceptHasInteraction = roomEditor->compPickerState;
            break;
        case ComponentTypes::InteracterComponent:
            roomEditor->entityConceptHasInteracter = roomEditor->compPickerState;
            break;
        case ComponentTypes::HitboxComponent:
            roomEditor->entityConceptHasHitbox = roomEditor->compPickerState;
            break;
        default:
            std::cout << "Invalid id, no such component can be added.\n";
        }
        break;

    case EditorHUDEvents::ActivateTextbox:
        std::cout << "Activated text input mode.\n";
        CurrentTextInputField = roomEditor->getHUD()->at(item_id);
        break;

        //RIP entityMaker-centricni kod
        /*
    case EditorHUDEvents::OpenEntityMaker:  //TODO: da ovo budu  univerzalni open i close eventovi - closeParent i 
        std::cout << "Opening entity maker...\n";                       //                          mozda openParent?
        roomEditor->e_openEMaker();
        //TODO: ovo napraviti [GOTOVO]
        break;
    case EditorHUDEvents::CloseEntityMaker:
        std::cout << "Closing entity maker...\n";
        roomEditor->e_closeEMaker();
        //TODO: i ovo napraviti [GOTOVO]
        break;
        */

    case EditorHUDEvents::SetModeToWall:
        std::cout << "set mode to wall object creation.\n";
        roomEditor->currentType = RoomEditor::TypeAdded::_Wall;
        break;
    case EditorHUDEvents::SetModeToInter:
        std::cout << "set mode to interactable object creation.\n";
        roomEditor->currentType = RoomEditor::TypeAdded::_Interactable;
        break;
    case EditorHUDEvents::SetModeToDyna:
        std::cout << "set mode to dynamic object creation.\n";
        roomEditor->currentType = RoomEditor::TypeAdded::_Dynamic;
        break;
    case EditorHUDEvents::AddSprite:
        std::cout << "Sprite adding event started...\n";
        e_addSprite();
        break;

    default:
        std::cout << "Invalid event ID! \n";
    }
}

bool Game::checkUIClick(sf::Vector2i& mousePos, std::vector<int>* event_ids, int* object_id)
{
    bool clickedOnUiElement = false;

    for (int i = 0; i < roomEditor->getHUD()->size(); i++)
    {
        if (roomEditor->getHUD()->at(i)->checkClick(mousePos, window) and roomEditor->getHUD()->at(i)->m_clickable and roomEditor->getHUD()->at(i)->m_active)
        {
            clickedOnUiElement = true;
            *event_ids = roomEditor->getHUD()->at(i)->m_events;
            *object_id = i;
        }
    }
    //TODO: proveriti treba li ovde ista da se uradi
    for (int i = 0; i < roomEditor->getSpritePreviews()->size(); i++)
    {
        if (roomEditor->getSpritePreviews()->at(i).checkClick(mousePos, window) and roomEditor->getSpritePreviews()->at(i).m_clickable)
        {
            clickedOnUiElement = true;
            *event_ids = roomEditor->getSpritePreviews()->at(i).m_events;
            *object_id = i;
        }
    }
    return clickedOnUiElement;
}

void Game::e_saveRoom()
{
    std::string roomName = "";
    std::cout << "Please input a name for the room (no spaces allowed, no extension needed, type C to cancel): ";
    std::cin >> roomName;
    if (roomName == "C")
    {
        std::cout << "Cancelled saving.\n";
        return;
    }
    roomEditor->saveRoom("Resources/Rooms/" + roomName + ROOM_FILE_EXTENSION);
    roomEditor->saveSprites("Resources/Sprites/Lists/" + roomName + SPRITE_LIST_FILE_EXTENSION);
    std::cout << roomName << " has been saved!\n";
}

void Game::e_loadRoom()
{
    std::string roomName;

    std::cout << "Input a room name:\n";
    std::cin >> roomName;
    roomEditor->loadRoom("Resources/Rooms/" + roomName + ROOM_FILE_EXTENSION);
    roomEditor->loadSprites("Resources/Sprites/Lists/" + roomName + SPRITE_LIST_FILE_EXTENSION);
    std::cout << roomName << " has been loaded!\n";
}

void Game::e_addSprite()
{
    char input = ' ';
    std::string spritename;
    std::string sprite_editorName;
    sf::Vector2f spriteSheetSize;
    sf::Vector2f spriteSheetPos;
    sf::Vector2f spriteScale;
    float spriteFPS;
    char is3D = ' ';

    while (input != 'E' and input != 'N')
    {
        std::cout << "Do you want to add an existing finished sprite or create a new one? [E/N]\n";
        std::cin >> input;
    }
    if (input == 'E')
    {
        std::cout << "Please input the filename of the sprite...\n";
        //todo: sprite from file
    }
    else if (input == 'N')
    {
        std::cout << "Input the filename of this sprite's image.\n";
        std::cin >> spritename;
        spritename = "Resources/Textures/" + spritename;

        std::cout << "Input the name this sprite should have in editor.\n";
        std::cin >> sprite_editorName;

        std::cout << "Input the size of a single frame of this sprite's animation:\n";
        std::cout << "Width: ";
        std::cin >> spriteSheetSize.x;
        std::cout << "Height: ";
        std::cin >> spriteSheetSize.y;

        std::cout << "Input the position of the starting frame of this sprite's animation:\n";
        std::cout << "Width: ";
        std::cin >> spriteSheetPos.x;
        std::cout << "Height: ";
        std::cin >> spriteSheetPos.y;

        std::cout << "Input the scale of the sprite (1, 1 for default):\n";
        std::cout << "Width: ";
        std::cin >> spriteScale.x;
        std::cout << "Height: ";
        std::cin >> spriteScale.y;

        std::cout << "Input the fps of the sprite's animation (0 for no animation):\n";
        std::cin >> spriteFPS;

        while (is3D != 'Y' and is3D != 'N')
        {
            std::cout << "Does the sprite have depth? (Y/N):";
            std::cin >> is3D;
        }
        roomEditor->addSprite(Sprite({0,0}, spriteSheetPos, spriteFPS, spritename, sprite_editorName, spriteSheetSize, spriteScale, (is3D == 'Y')));
    }
}

void Game::e_createWall()
{
    sf::Vector2f wallSize;
    sf::Vector2f wallPos;
    sf::Color c;
    wallSize = roomEditor->m_objectAddingBorder.getSize();
    //sf::Vector2f wallPos = window->mapPixelToCoords({ (int)roomEditor->m_objectAddingBorder.getPositionShape().x, (int)roomEditor->m_objectAddingBorder.getPositionShape().y});
    wallPos = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera) - wallSize;
    int colorINT;
    std::cout << "Please input a color: \n";
    std::cin >> colorINT;
    c = sf::Color(colorINT);
    std::cout << "adding wall...\n";
    //roomEditor->getRoom()->walls.push_back(Wall(wallSize, wallPos, c));
    //roomEditor->addWall(wallSize, wallPos, c);  //TODO: ZASTO NE RADI???
    std::cout << "YOU SHOULD NEVER BE SEEING THIS MESSAGE THIS FUNCTION IS NO LONGER OPERATIONAL [Game::e_createWall(noargs)]\n";
    std::cout << "Wall added!\n";
    //std::cout << "Wall stats: " << roomEditor->getRoom()->walls.at(roomEditor->getRoom()->walls.size()).form.getSize().x
    //   << "/" << roomEditor->getRoom()->walls.at(roomEditor->getRoom()->walls.size()).form.getSize().y << "\n";

}

void Game::e_createInteractable()
{
    sf::Vector2f interSize = roomEditor->m_objectAddingBorder.getSize();
    sf::Vector2f interPos = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera) - interSize;
    std::cout << "Position: " << interPos.x << "/" << interPos.y << "\n";
    int color;
    std::string fname;
    std::string spritename;
    sf::Vector2f spritePos = { 0,0 }; // UNUSED?
    sf::Vector2f spriteSheetSize = { 0,0 };
    sf::Vector2f spriteSheetPos = { 0,0 };
    sf::Vector2f spriteScale = { 0,0 };
    int spriteFPS = 0;
    char is3D = ' ';
    char cancel = ' ';

    sf::Color sf_color;

    std::cout << "Creating interactable. Cancel? (Y/N): ";
    while (cancel != 'Y' and cancel != 'N')
    {
        std::cin >> cancel;
    }
    if (cancel == 'Y')
    {
        return;
    }


    std::cout << "If you want a custom color for the object, input it now. Otherwise, type 0.\n";
    std::cin >> color;
    if (color != 0)
    {
        sf_color = sf::Color(color);
    }
    std::cout << "Input the filename of the interaction event.\n";
    std::cin >> fname;
    fname = "Resources/Scripts/" + fname;

    std::cout << "Input the filename of the sprite this interactable should have.\n";
    std::cin >> spritename;
    spritename = "Resources/Textures/" + spritename;
    std::cout << "Input the size of a single frame of this sprite's animation:\n";
    std::cout << "Width: ";
    std::cin >> spriteSheetSize.x;
    std::cout << "Height: ";
    std::cin >> spriteSheetSize.y;

    std::cout << "Input the position of the starting frame of this sprite's animation:\n";
    std::cout << "Width: ";
    std::cin >> spriteSheetPos.x;
    std::cout << "Height: ";
    std::cin >> spriteSheetPos.y;

    std::cout << "Input the scale of the sprite (1, 1 for default):\n";
    std::cout << "Width: ";
    std::cin >> spriteScale.x;
    std::cout << "Height: ";
    std::cin >> spriteScale.y;

    std::cout << "Input the fps of the sprite's animation (0 for no animation):\n";
    std::cin >> spriteFPS;

    while (is3D != 'Y' and is3D != 'N')
    {
        std::cout << "Does the sprite have depth? (Y/N):";
        std::cin >> is3D;
    }

    //roomEditor->addInteractable(interPos, interSize, sf_color, fname, spritename, spritePos, spriteSheetSize, spriteSheetPos, spriteScale, spriteFPS, is3D);
    //std::cout << "Position: " << roomEditor->getRoom()->interactables.at(roomEditor->getRoom()->interactables.size() - 1).form.getPosition().x
        //<< " / " << roomEditor->getRoom()->interactables.at(roomEditor->getRoom()->interactables.size() - 1).form.getPosition().y << "\n";
    std::cout << "YOU SHOULD NEVER BE SEEING THIS MESSAGE THIS FUNCTION IS NO LONGER OPERATIONAL [Game::e_createInteractable(noargs)]\n";
}

/*
std::string Game::openFile(const char* filter)
{
    OPENFILENAMEA ofn;
    char szFile[260] = { 0 };
    ZeroMemory(&ofn, sizeof(OPENFILENAMEA));
    ofn.lStructSize = sizeof(OPENFILENAMEA);
    ofn.hwndOwner = window->getSystemHandle();
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = filter;
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileName(&ofn) == true)
    {
        return ofn.lpstrFile;
    }
    return std::string();
}
*/

void Game::waitUntilGainedFocus(sf::Window* window)
{
    sf::Event event;
    while (true) {
        if (window->waitEvent(event) && event.type == sf::Event::GainedFocus) {
            return;
        }
    }
}

void Game::addText(std::string filename)
{
	textbox->fileToVector(filename);
}

void Game::changeState(int state)
{
    switch (state) //debug?
    {
    case Overworld:
        testColor = sf::Color(75, 0, 0, 255);
        break;
    case Combat:
        testColor = sf::Color(211, 211, 211, 255);
        break;
    }


	if (state < Last)
	{
		currentState = state;
	}
}

void Game::update(float dt)
{
    //std::cout << "Updating...\n";
    deltaTIME = sf::seconds(this->dt);
    elapsedTIME += deltaTIME;
    //std::cout << elapsedTIME.asSeconds() << "\n";
    //p.dt = dt;

    eventUpdate();

    switch (currentState)
    {
    case MainMenu:
        break;

    case Overworld:
        updateOverworld();
        break;

    case Combat:
        updateCombat();
        break;
    case Editor:
        updateRoomEditor(roomEditor);
        break;
    }
    if (menusOpen)
    {
        //std::cout << "updating " << menus.size() << " menu(s) with " << menus[0].optionTexts.size() << " option(s).\n";
        updateMenus();
    }
    window->display();
}

void Game::updateOverworld()
{
    //std::cout << "updating OW...\n";

    //event poller
    sf::Event event;
    while (window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window->close();
    }


    //crtanje
    camera.setSize(1280, 720);
    camera.setCenter(m_registry.hitboxes.at(cameraTarget).box.getPosition());
    //camera.setCenter(p.hitbox.box.getPosition().x + p.hitbox.box.getSize().x / 2, p.hitbox.box.getPosition().y + p.hitbox.box.getSize().y / 2);
    window->setView(camera);

    int objectsDrawn = 0;
    spritesToDraw.clear();
    otherShapesToDraw.clear();

    for (entity e = 1; e <= game_entityCount; e++)
    {
        if (m_registry.sprites.contains(e))
        {
            m_registry.sprites[e].sprite.setSpritePos(m_registry.sprites[e].pos);
            if (m_registry.sprites[e].sprite.sprite.getGlobalBounds().intersects(getViewBounds(camera)))
            {
                spritesToDraw.push_back(&m_registry.sprites[e].sprite);
            }
        }
        if (m_registry.hitboxes.contains(e))
        {
            if (m_registry.hitboxes[e].box.getGlobalBounds().intersects(getViewBounds(camera)))
            {
                otherShapesToDraw.push_back(&m_registry.hitboxes[e].box);
            }
        }
        if (m_registry.interacter_comps.contains(e))
        {
            if (m_registry.interacter_comps[e].hitbox.getGlobalBounds().intersects(getViewBounds(camera)))
            {
                otherShapesToDraw.push_back(&m_registry.interacter_comps[e].hitbox);
            }
        }
        if (m_registry.interaction_comps.contains(e))
        {
            if (m_registry.interaction_comps[e].hitbox.getGlobalBounds().intersects(getViewBounds(camera)))
            {
                otherShapesToDraw.push_back(&m_registry.interaction_comps[e].hitbox);
            }
        }
        
        //TODO: HITBOXI ITD.


        //m_spriteSystem.render(registry, window);
        //m_interactionSystem.render(registry, window);
        //m_hitboxSystem.render(registry, window);
    }

    /*
    for (int i = 0; i < walls->size(); i++)
    {
        if ((*walls)[i].form.getGlobalBounds().intersects(getViewBounds(camera)))
        {
            otherShapesToDraw.push_back(&(*walls)[i].form);
            //window->draw((*walls)[i].form);
            //objectsDrawn++;
            //std::cout << "Drew wall: " << i << "\n";
        }

    }
    for (int i = 0; i < interactables->size(); i++)
    {
        (*interactables)[i].sprite.updateSprite(deltaTIME);
        if ((*interactables)[i].sprite.sprite.getGlobalBounds().intersects(getViewBounds(camera)))
        {
            spritesToDraw.push_back(&(*interactables)[i].sprite);
            //window->draw((*interactables)[i].sprite.sprite);
            //objectsDrawn++;
            //window->draw((*interactables)[i].form);
            otherShapesToDraw.push_back(&(*interactables)[i].form);
            //objectsDrawn++;
        }
    }
    for (int i = 0; i < dynamicObjects->size(); i++)
    {
        (*dynamicObjects)[i].sprite.updateSprite(deltaTIME);
        runUpdateScript(&(*dynamicObjects)[i]);
        if ((*dynamicObjects)[i].sprite.sprite.getGlobalBounds().intersects(getViewBounds(camera)))
        {
            spritesToDraw.push_back(&(*dynamicObjects)[i].sprite);
            //window->draw((*dynamicObjects)[i].sprite.sprite);
            objectsDrawn++;

            otherShapesToDraw.push_back(&(*dynamicObjects)[i].wall.form);
            objectsDrawn++;
        }
        
    }
    */

    //window->draw(p.sprite.sprite);
    //spritesToDraw.push_back(&p.sprite);
    //objectsDrawn++;
    //window->draw(p.hitbox.box);
    //otherShapesToDraw.push_back(&p.hitbox.box);
    //objectsDrawn++;
    //window->draw(p.form);

    //std::cout << "updating sprites...\n";

    splitSprites();
    sortSprites();

    draw2dSprites();
    draw3dSprites();
    drawOther();

    //std::cout << "Drew " << objectsDrawn << " objects.\n";

    window->setView(window->getDefaultView());

    //textbox
    if (textbox->active)
    {
        window->draw(textbox->choiceBox);
        window->draw(textbox->box);
        window->draw(textbox->displayText);
        for (int i = 0; i < textbox->choiceTexts.size(); i++)
        {
            window->draw(textbox->choiceTexts[i]);
        }
        window->draw(textbox->marker);
    }

    /*
    for (int i = 0; i < overlays.size(); i++)
    {
        if (overlays[i].hasSprite)
        {
            overlays[i].sprite.updateSprite(deltaTIME);
            //std::cout << "updated overlay\n";
            window->draw(overlays[i].sprite.sprite);
        }
        if (overlays[i].hasShape)
        {
            window->draw(overlays[i].shape);
        }

    }
    */

    //p.update();
    for (entity e = 1; e <= game_entityCount; e++)
    {
        m_movement.update(m_registry, e);
        m_transformSystem.update(m_registry, e , dt, game_entityCount);
        m_spriteSystem.update(m_registry, e, dt);
    }
    m_interactionSystem.update(m_registry, zReady);
    textbox->updateMarker();

    //std::cout << "Player position: " << p.position.x << " / " << p.position.y << "\n";

    //window->display();
}

void Game::updateCombat()
{
    //event poller
    sf::Event event;
    while (window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window->close();
    }

    //z dugme
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z) == true and zReady == true)
    {
        if (textbox->canReadInput and textbox->active) // mozda citavu funkciju u ovo? ne znam
        {
            if (textbox->picking)
            {
                std::cout << "Made a choice... \n";
                textbox->lineIndex = textbox->linesToDisplay[textbox->lineIndex].responses[textbox->currentChoiceIndex].second;
                textbox->picking = false;
                std::cout << "jumping to line " << textbox->lineIndex << "\n";
            }
            textbox->nextText();
        }
    }
    zReady = !sf::Keyboard::isKeyPressed(sf::Keyboard::Z);

    //NAPADANJE
   

    if (!textbox->active)
    {
        if (attackerIndex < enemyTeam.size())
        {
            std::cout << "adding text\n";
            addText(enemyTeam[attackerIndex].attack);
            textbox->nextText();
            std::cout << "attacked...\n";
            attackerIndex++;
        }
        else
        {
            attackerIndex = 0;
        }
    }

    //DRAWUJE SLIKE
    for (int i = 0; i < enemyTeam.size(); i++)
    {
        window->draw(enemyTeam[i].sprite);
    }

    //textbox
    if (textbox->active)
    {
        window->draw(textbox->choiceBox);
        window->draw(textbox->box);
        window->draw(textbox->displayText);
        for (int i = 0; i < textbox->choiceTexts.size(); i++)
        {
            window->draw(textbox->choiceTexts[i]);
        }
        window->draw(textbox->marker);

    }

    textbox->updateMarker();

    //window->display();
}

void Game::updateMenus()
{
    sf::Event event;
    if (window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window->close();
        }
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z) == true and zReady == true)
    {
        //treba update da koristi addScript

        if (menus[menus.size() - 1].options[menus[menus.size() - 1].optionIndex].scriptIndex == -1)
        {
            startScript(menus[menus.size() - 1].options[menus[menus.size() - 1].optionIndex].myEvent);
            //textbox->nextText(); //verovatno ne treba jer sam zamenio addText sa startScript
        }
        else
        {
            startScript(menus[menus.size() - 1].options[menus[menus.size() - 1].optionIndex].scriptIndex);
        }
        
    }
    zReady = !sf::Keyboard::isKeyPressed(sf::Keyboard::Z);

    menus[0].updateCursor();

    for (int i = 0; i < menus.size(); i++)
    {
        menus[i].drawAll(window);
    }
    //menus[0].drawAll(window);
    
}

void Game::updateRoomEditor(RoomEditorECS* r)
{
    //TODO: napraviti da ovo radi
    
    //std::cout << "\nthe cycle begins anew\n";
    //event poller
    sf::Event event;
    while (window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window->close();
        if (event.type == sf::Event::TextEntered)
        {
            //std::cout << "Entered char: " << event.text.unicode << " .\n";
            if (CurrentTextInputField != nullptr and event.text.unicode < 128) //TODO: ovo promeniti po potrebi
            {
                std::string text = CurrentTextInputField->m_text.getString();
                if (event.text.unicode == '\b' and text.size() > 0)
                {
                    text.erase(text.size() - 1);
                }
                else if(event.text.unicode > 8 and event.text.unicode < 128)
                {
                    text += static_cast<char>(event.text.unicode);
                }
                CurrentTextInputField->m_text.setString(text);
            }
        }
        /*
        if (event.type == sf::Event::LostFocus)
        {
            roomEditor->m_windowActive = false;
            std::cout << "LOST FOCUS\n";
        }

        if (event.type == sf::Event::GainedFocus)
        {
            roomEditor->m_windowActive = true; //UNUSED ZA SAD
            std::cout << "GAINED FOCUS\n";
        }
        */
        
    }

     //std::cout << "updating movement\n";
    roomEditor->updateMovementInEditor(dt);

    //crtanje
    camera.setSize(1280, 720);
    camera.setCenter(roomEditor->getViewPosition());
    window->setView(camera);

    //std::cout << "clearing sprites\n";
    spritesToDraw.clear();
    otherShapesToDraw.clear();

    //TODO: ECS spriteovi [Obavljeno?]
    //TODO: Spriteovi imaju nekakav offset? Mislim da je problem u
    //      tome sto se oni generisu na nekim bezveze koordinatama 
    //      pa tek u svom logic updateu budu pomereni na tacne pozicije. Nezgodno.
    //      Ideja za resenje: "update sprite positions" dugme koje ih sve snappuje na mesto po potrebi. [GOTOVO?]

    for (entity e = 1; e <= game_entityCount; e++)
    {
        if (m_registry.sprites.contains(e))
        {
            m_registry.sprites[e].pos.x = m_registry.transforms[e].pos.x;
            m_registry.sprites[e].pos.y = m_registry.transforms[e].pos.y;
            m_registry.sprites[e].sprite.sprite.setPosition(m_registry.sprites[e].pos);
            if (m_registry.sprites[e].sprite.sprite.getGlobalBounds().intersects(getViewBounds(camera)))
            {
                spritesToDraw.push_back(&m_registry.sprites[e].sprite);
            }
        }
        if (m_registry.hitboxes.contains(e))
        {
            m_registry.hitboxes[e].box.setPosition(m_registry.transforms[e].pos + m_registry.hitboxes[e].posOffset);
            if (m_registry.hitboxes[e].box.getGlobalBounds().intersects(getViewBounds(camera)))
            {
                otherShapesToDraw.push_back(&m_registry.hitboxes[e].box);
            }
        }
        if (m_registry.interacter_comps.contains(e))
        {
            m_registry.interacter_comps[e].hitbox.setPosition(m_registry.transforms[e].pos + m_registry.interacter_comps[e].posOffset);
            if (m_registry.interacter_comps[e].hitbox.getGlobalBounds().intersects(getViewBounds(camera)))
            {
                otherShapesToDraw.push_back(&m_registry.interacter_comps[e].hitbox);
            }
        }
        if (m_registry.interaction_comps.contains(e))
        {
            if (m_registry.interaction_comps[e].hitbox.getGlobalBounds().intersects(getViewBounds(camera)))
            {
                otherShapesToDraw.push_back(&m_registry.interaction_comps[e].hitbox);
            }
        }
    }



    // T-O-D-O: player sprite
    //nije vise validan todo, samo cuvam za uspomenu, promenio
    //sam da ne bi izlazio na ctrl+f

    splitSprites();
    sortSprites();

    draw2dSprites();
    draw3dSprites();
    //std::cout << "about to draw other sprites...\n";
    drawOther();

    sf::RectangleShape roomHitbox;
    roomHitbox.setFillColor(sf::Color::Transparent);
    roomHitbox.setOutlineColor(sf::Color::White);
    roomHitbox.setPosition(0, 0);
    roomHitbox.setSize(roomEditor->getRoomSize());

    window->draw(roomHitbox);


    //mouse text

    window->setView(window->getDefaultView());

    std::string mouseCoordsString = "";
    //sf::Vector2i mouseCoordsVector;
    //sf::Vector2i mouseWindowPos = mouseCoordsVector; //ne znam zasto ovo stoji ovde
    sf::Vector2i mouseWindowPos = sf::Mouse::getPosition(*window);
    sf::Vector2f MouseWorldPos = window->mapPixelToCoords(mouseWindowPos, camera);

    /*std::cout << "mouse pos:\n"
        << "Window: " << mouseWindowPos.x << "/" << mouseWindowPos.y << "\n"
        << "World: " << MouseWorldPos.x << "/" << MouseWorldPos.y << "\n";
    */

    //mouseCoordsVector = sf::Mouse::getPosition(*window);
    /*
    if (roomEditor->m_mouseCoordsGlobal)
    {
        mouseCoordsVector = sf::Mouse::getPosition();
    }
    else
    {
        mouseCoordsVector = sf::Mouse::getPosition(*window);
    }
    */
    //MouseWorldPos; //TODO: koordinate ne rade dobro [OBAVLJENO?]

    if (roomEditor->m_mouseCoordsGlobal)
    {
        mouseCoordsString = std::to_string(mouseWindowPos.x) + "/" + std::to_string(mouseWindowPos.y);
    }
    else
    {
        mouseCoordsString = std::to_string(MouseWorldPos.x) + "/" + std::to_string(MouseWorldPos.y);
    }

    roomEditor->HUD_mouseCoordText.setString(mouseCoordsString);
    roomEditor->HUD_mouseCoordText.setPositionText(mouseWindowPos.x + 16, mouseWindowPos.y + 16);

    if (roomEditor->compPickerState == ADDING_COMPONENT)
    {
        roomEditor->HUD_entityMakerComponentListBG.setString("Select a type \nof component \nto add:");
    }
    else
    {
        roomEditor->HUD_entityMakerComponentListBG.setString("Select a type \nof component \nto remove:");
    }

    std::string conceptDesc = "";
    conceptDesc += "Sprite: " + std::to_string(roomEditor->entityConceptHasSprite) + '\n';
    conceptDesc += "Transform: " + std::to_string(roomEditor->entityConceptHasTransform) + '\n';
    conceptDesc += "Movement: " + std::to_string(roomEditor->entityConceptHasMovement) + '\n';
    conceptDesc += "Interaction: " + std::to_string(roomEditor->entityConceptHasInteraction) + '\n';
    conceptDesc += "Interacter: " + std::to_string(roomEditor->entityConceptHasInteracter) + '\n';
    conceptDesc += "Hitbox: " + std::to_string(roomEditor->entityConceptHasHitbox) + '\n';
    roomEditor->HUD_entityMakerConceptDescription.setString(conceptDesc);
    //std::cout << roomEditor->compPickerState << "\n";
    //std::cout << "mouse pos: " << mouseCoordsVector.x << " / " << mouseCoordsVector.y << "\n";

    //roomEditor->m_mouseCoordText.setPosition(0, 0);


    //dodavanje objekata
    //TODO: promeniti kad implementiram novo dodavanje
    if (roomEditor->m_addingObject)
    {
        //roomEditor->m_objectAddingBorder.setSize(mouseCoordsVector.x, mouseCoordsVector.y)
        roomEditor->updateAddingBorder(mouseWindowPos, window);

    }
    updateMouseInEditor(mouseWindowPos);


    roomEditor->render(window);

    //TODO: zavrsiti
}

void Game::updateMouseInEditor(sf::Vector2i& mousePos)
{
    bool clickedOnUiElement = false;
    std::vector<int> event_ids = { 0 };
    int object_id = 0;


    if (roomEditor->m_leftMouseReady and sf::Mouse::isButtonPressed(sf::Mouse::Left)) //TODO: mis ne treba da bude aktivan kad nije u prozoru
    {
        std::cout << "clicked (LMB).\n";
        std::cout << "Mouse position in world coords: " << mousePos.x << "/" << mousePos.y << "\n";
        CurrentTextInputField = nullptr;

        clickedOnUiElement = checkUIClick(mousePos, &event_ids, &object_id);

        if (clickedOnUiElement)
        {
            std::cout << "clicked on a UI element.\n";
            for (int i = 0; i < event_ids.size(); i++)
            {
                runEditorEvent(event_ids.at(i), object_id); //TODO: treba i ID itema (?) [GOTOVO]
            }
            roomEditor->m_addingObject = false;
            roomEditor->m_objectAddingBorder.setOutlineColorShape(sf::Color::Transparent);
        }
        else
        {
            if (!roomEditor->m_addingObject)
            {
                roomEditor->m_addingObject = true;
                roomEditor->m_objectAddingBorder.setOutlineColorShape(sf::Color::White);
                roomEditor->m_objectAddingBorder.setPositionShape(mousePos.x, mousePos.y);
            }
            else
            {
                //add object

                switch (roomEditor->currentType)
                {
                case RoomEditor::TypeAdded::_Wall:
                    e_createWall();
                    break;

                case RoomEditor::TypeAdded::_Interactable: //TODO: nesto ne valja ovde.
                    e_createInteractable();
                    break;
                }
                roomEditor->m_addingObject = false;
                roomEditor->m_objectAddingBorder.setOutlineColorShape(sf::Color::Transparent);
            }
        }
    }
    roomEditor->m_leftMouseReady = !sf::Mouse::isButtonPressed(sf::Mouse::Left);

    if (roomEditor->m_rightMouseReady and sf::Mouse::isButtonPressed(sf::Mouse::Right))
    {
        std::cout << "clicked (RMB).\n";
        roomEditor->m_mouseCoordsGlobal = !roomEditor->m_mouseCoordsGlobal;
    }
    roomEditor->m_rightMouseReady = !sf::Mouse::isButtonPressed(sf::Mouse::Right);
}


void Game::runUpdateScript(entity id)
{
    //std::cout << "ran update script at index" << object->updateScriptIndex << std::endl;
}

void Game::eventUpdate()
{
    bool wasWaiting = (global->textboxWaitTime.asSeconds() > 0);
    //totalTime += dt;
    /*
    if (totalTime > 1.0f)
    {
        totalTime -= 1.0f;
        global->textboxWaitTime -= sf::seconds(1 * global->textboxWaitTime.asSeconds() > 0);
    }
    */

    if (global->textboxWaitTime.asSeconds() > 0)
    { 
        std::cout << "wait reamining: " << global->textboxWaitTime.asSeconds() << ", passed " << dt << ".\n"; 
        global->textboxWaitTime -= sf::seconds(dt);
    }
    if (global->textboxWaitTime < sf::seconds(0))
    {
        global->textboxWaitTime = sf::seconds(0);
    }
    //global->textboxWaitTime -= sf::seconds(dt * global->textboxWaitTime.asSeconds() > 0);

    textbox->canReadInput = (global->textboxWaitTime.asSeconds() <= 0);
    if (wasWaiting and global->textboxWaitTime.asSeconds() <= 0)
    {
        std::cout << "Done waiting!\n";
        global->textboxWaitTime = sf::seconds(0);
        textbox->nextText();
    }

    if (global->textboxNeedsClosing)
    {
        textbox->turnOff();
        global->textboxNeedsClosing = false;
    }
    if (global->menuNeedsClosing)
    {
        menus.pop_back();
        if (menus.size() == 0)
        {
            menusOpen = false;
        }
        global->menuNeedsClosing = false;
    }
    if (global->allMenusNeedClosing)
    {
        menus.clear();
        menusOpen = false;
        global->allMenusNeedClosing = false;
    }
    //p.move(global->playerMove.x, global->playerMove.y);
    global->playerMove = { 0.f, 0.f };
}

void Game::printData()
{
    std::cout << "Loaded scripts: " << listOfScripts.size() << "\n";
    std::cout << "Loaded textures: " << ResourceManager::getNumberOfTextures() << "\n";
}

