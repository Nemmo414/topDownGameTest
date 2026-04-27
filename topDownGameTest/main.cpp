#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
//#include "Player.h"
#include "Game.h"
#include "Wall.h"
//#include "Room.h" 
//#include "ECS.h"

int main()
{
    /*
    ECSGame egg;
    entity test = 1;
    egg.getRegistry().transforms[test] = transformComponent
    {
        { 0,0 },
        { 10,10 },
        { 80,80 }
    };

    egg.getRegistry().movement_comps[test] = movement_component{};
    sf::RectangleShape rec_eggy;
    rec_eggy.setOutlineColor(sf::Color::Red);
    rec_eggy.setOutlineThickness(2.f);
    rec_eggy.setFillColor(sf::Color::Transparent);
    rec_eggy.setSize({150, 66});

    egg.getRegistry().hitboxes[test] = hitboxComponent
    {
        rec_eggy,
        {25,200},
        true
    };

    egg.getRegistry().interacter_comps[test] = interacterComponent
    {
        rec_eggy,
        {50,50}
    };
        
    Sprite s({ 100,100 }, { 0,0 }, 0, "Resources/Textures/testSprite.png", "brrrah", {202, 268}, {1,1}, true);
    s.myT = ResourceManager::getTexture("Resources/Textures/testSprite.png");
    egg.getRegistry().sprites[test] = spriteComponent
    {
        {100,100},
        s
    };

    entity block = 2;
    egg.getRegistry().transforms[block] = transformComponent
    {
        { 300,300 },
        {0,0},
        {0,0}
    };
    sf::RectangleShape interRect;
    interRect.setFillColor(sf::Color::Transparent);
    interRect.setOutlineColor(sf::Color::Red);
    interRect.setOutlineThickness(2.f);
    interRect.setSize({ 64, 64 });
    interRect.setPosition(egg.getRegistry().transforms[block].pos.x, egg.getRegistry().transforms[block].pos.y);
    egg.getRegistry().interaction_comps[block] = interactionComponent
    {
        interRect,
        "aaa"
        
    };
    deleteEntity(egg.getRegistry(), block);
    
    entity block2 = 3;

    egg.getRegistry().transforms[block2] = transformComponent
    {
        { 300,300 },
        {0,0},
        {0,0}
    };
    
    sf::RectangleShape interRect2;
    interRect2.setFillColor(sf::Color::Transparent);
    interRect2.setOutlineColor(sf::Color::Red);
    interRect2.setOutlineThickness(2.f);
    interRect2.setSize({ 64, 64 });
    interRect2.setPosition(egg.getRegistry().transforms[block2].pos.x, egg.getRegistry().transforms[block2].pos.y);
   
    egg.getRegistry().interaction_comps[block2] = interactionComponent
    {
        interRect2,
        "aaa"

    };

    sf::RectangleShape wallRect;
    wallRect.setOutlineColor(sf::Color::Green);
    wallRect.setOutlineThickness(2.f);
    wallRect.setFillColor(sf::Color::Transparent);
    wallRect.setSize({ 56, 56 });
    wallRect.setPosition(egg.getRegistry().transforms[block2].pos.x, egg.getRegistry().transforms[block2].pos.y);

    egg.getRegistry().hitboxes[block2] = hitboxComponent
    {
        wallRect,
        {4,4},
        true
    };
    std::cout << block2 << "\n";
    //egg.getRegistry().sprites[test].sprite = s;
    //std::cout << std::to_string(true) << "\n";
    //std::cout << getExtension("filename.png.txt.exe\n");



    egg.setWindow(&window);

    sf::Clock eClock;

    egg.prepEditor();
    */

    /*
    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if(event.type == sf::Event::Closed)
            {
                window.close();
            }
        }
        egg.dt = eClock.restart().asSeconds();
        egg.update();
        egg.render();
    }
    */
    //return 0;
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Utorak i cetvrtak: Deluxe Edition [BETA 1.0]", sf::Style::Close);
    window.setFramerateLimit(30); //treba da bude 30
    window.setPosition({600, 150});

    ResourceManager r();
    
    //potencijalno losa ideja!!
    window.clear(sf::Color::Black);
    window.display();
                                //ovde sam hteo neki lazni loading screen tako sto bih rekao window objektu da
                                //nacrta loading text na crnom ekranu *pre* nego sto ista pametno uradi, i to
                                //se onda obrise kad dobije nesto pametno da crta. Ideji treba jos razmatranja.

    //rip loading text
    /*
    sf::Text loadingText;
    sf::Font font;
    font.loadFromFile("Resources/Fonts/Minecraft.ttf");

    loadingText.setCharacterSize(48);
    loadingText.setFillColor(sf::Color::White);
    loadingText.setFont(font);
    loadingText.setOrigin(300, 300);

    window.clear(sf::Color::Black);

    window.draw(loadingText);

    window.display();

    */
    //kraj lose ideje

    sf::Image windowIcon;
    if (!windowIcon.loadFromFile("Resources/Graphics/Meta/icon.PNG"))
    {
        std::cout << "\n\n\nPROGRAM EXECUTION FAILED because the app couldn't find the window icon of all things.\n\n\n";
        window.close();
    }
    window.setIcon(windowIcon.getSize().x, windowIcon.getSize().y, windowIcon.getPixelsPtr());



    //test fonta
    sf::Font f1;
    f1.loadFromFile("Resources/Fonts/Minecraft.ttf");

    //error sprite
    Sprite error_Sprite({ 100,100 }, { 0,0 }, 0, "Resources/Textures/testSprite.png", "brrrah", { 202, 268 }, { 1,1 }, true);

    sf::Text entity_count_text;
    entity_count_text.setFont(f1);
    entity_count_text.setPosition(0,0);
    entity_count_text.setString("Entities: ");

    //sf::Image* wIcoPtr = &windowIcon;
    //delete wIcoPtr;

    //Player p;
    Game game;
    Room theRoom2003;
    Global g;
    RoomEditor roomEditor(&g, &f1);
    RoomEditorECS coolerRoomEditor;
    coolerRoomEditor.prep(&g, &f1);

    //roomEditor.loadRoom("C:/Users/user N/Desktop/room.txt");

    registry reg;
    reg.transforms[1] = transformComponent
    {
        { 0,0 },
        { 10,10 },
        { 80,80 }
    };
    reg.movement_comps[1] = movement_component{};

    sf::RectangleShape rec_reggy;
    rec_reggy.setOutlineColor(sf::Color::Red);
    rec_reggy.setOutlineThickness(2.f);
    rec_reggy.setFillColor(sf::Color::Transparent);
    rec_reggy.setSize({ 150, 66 });
    reg.hitboxes[1] = hitboxComponent
    {
        rec_reggy,
        {25,200},
        true
    };

    Sprite s({ 100,100 }, { 0,0 }, 0, "Resources/Textures/testSprite.png", "brrrah", { 202, 268 }, { 1,1 }, true);
    s.myT = ResourceManager::getTexture("Resources/Textures/testSprite.png");
    reg.sprites[1] = spriteComponent
    {
        {100,100},
        s
    };
 
    game.m_registry = reg;
    game.game_entityCount = 1;
    game.cameraTarget = 1;
    game._font = f1;
    g.windowSize = {(float)window.getSize().x, (float)window.getSize().y};
    //std::cout << "Window size data: " << g.windowSize.x << "/" << g.windowSize.y << "\n";
    game.errorSprite = error_Sprite;
    
    //test boje
    sf::Color bgcolor = (sf::Color(75, 0, 0, 255));

    sf::Clock clock;

    //test muzike
    sf::Music testSong;
    if (!testSong.openFromFile("Resources/Music/tutorial_steal.mp3"))
        return -1; // error
    testSong.setLoop(true);
    //testSong.play();


    //combat sprite test

    sf::Texture t1;
    t1.loadFromFile("Resources/Textures/testSprite.png");
    std::cout << "NOTHING!! TEST\n";

    Combatant test1("You?", t1, "C:/Users/user N/Desktop/attack.txt");
    test1.sprite.setPosition({100, 200});
    game.enemyTeam.push_back(test1);

    Combatant test2("Me?", t1, "C:/Users/user N/Desktop/attack2.txt");
    test2.sprite.setPosition({ 500, 200 });
    game.enemyTeam.push_back(test2);

    //state
    game.changeState(Game::States::Editor);

    //p.game = &game;
    game.window = &window;
    game.global = &g;
    game.roomEditor = &coolerRoomEditor;

    //game.roomEditor->setFont(game._font);
    
    //menu test
    Menu menu;
    MenuItem m1("agh", "Resources/Events/MenuEvents/menu1.txt");      //rip 'brr' filename
    MenuItem m2("auugh", "Resources/Events/MenuEvents/menu1.txt");    //rip 'bruh' filename
    MenuItem m3("hhhrrr", "Resources/Events/MenuEvents/menu1.txt");
    menu.options.push_back(m1);
    menu.options.push_back(m2);
    menu.options.push_back(m3);
    menu.setStrings();
    game.menus.push_back(menu);

    game.menusOpen = false;

    //std::vector<Wall> walls;
    //std::vector<Interactable> interactables;
    Textbox textbox;
    textbox.global = &g;

    //Wall w1({ 50, 150 }, {210, 210}, sf::Color::Cyan);
    Wall w1;
    w1 = w1.wallFromString("50.000000,150.000000,210.000000,210.000000,22,119,114,");
    //w1 = w1.wallFromString("210.000000,210.000000,50.000000,150.000000,16777215,");
    Wall w2({ 150, 50 }, { 260, 210 }, sf::Color::Yellow);
    Wall w3({ 100, 120 }, { 410, 210 }, sf::Color::Green);
    //theRoom2003.walls.push_back(w1);
    //theRoom2003.walls.push_back(w2);
    //theRoom2003.walls.push_back(w3);


    //TEST
    std::cout << "YELLOW TOINT: " << std::to_string(sf::Color::Yellow.toInteger()) << "\n";
    //std::cout << std::stoi("4294902015") << "\n";
    std::cout << std::stoi("429490") << "\n";

    //Interactable i1({ 565, 300 }, { 75, 75 }, sf::Color::Magenta, {"A lonely pink shape.", "Who knows what it might be doing here?"});
    //Interactable i1({ 565, 300 }, { 75, 75 }, sf::Color::Magenta, "C:/Users/user N/Desktop/dialogue.txt");
    
    //sprite debug
    //sf::Sprite s1;
    //s1.setTexture(*ResourceManager::getTexture("C:/Users/user N/source/repos/topDownGameTest/topDownGameTest/Resources/Sprites/testSprite2.PNG"));

    //sf::Sprite s2;
    //s2.setTexture(*ResourceManager::getTexture("C:/Users/user N/source/repos/topDownGameTest/topDownGameTest/Resources/Sprites/testSprite.PNG"));
    //s2.setPosition({ 300, 300 });

    //Interactable i1;
    //i1 = i1.interactableFromString("565,300,75,75,255,0,255,C:/Users/user N/Desktop/dialogue.txt,Resources/Textures/fat_tree_test.png,565,300,64,64,0,0,2,2,0,1,spr_fat,");
    //Interactable i2;
    //i2 = i2.interactableFromString("765,300,80,80,255,0,255,C:/Users/user N/Desktop/dialogue.txt,Resources/Textures/alhemicar.png,765,300,1280,720,0,0,0.25,0.25,0,1,spr_fat,");
    //std::cout << i2.interactableInfoToString() + "\n";
    //std::cout << i2.sprite.sprite.getScale().x << "/" << i2.sprite.sprite.getScale().y;

    
    //std::cout << "i2 coords:" << i1.form.getPosition().x << "/" << i1.form.getPosition().y << "\n"; 
    
    //theRoom2003.interactables.push_back(i1);
    //theRoom2003.interactables.push_back(i2);

    //DynamicObject d1({ 800, 500 }, { 50, 50 }, { 0 , 0 }, { 60, 60 }, "#NONE", "#NONE", true, "Resources/Textures/testSprite.PNG", { 0, 0 }, { 202, 268 }, 0.5, 0, true);

    //theRoom2003.dynamicObjects.push_back(d1);

    OverlayImage rain({256, 144}, sf::Color::White, "Resources/Graphics/rain_3frames.png", true, false, 6, 5);
    //game.overlays.push_back(rain);

    //game.walls = &theRoom2003.walls;
    //game.interactables = &theRoom2003.interactables;
    //game.dynamicObjects = &theRoom2003.dynamicObjects;
    game.textbox = &textbox;
    game.clock = &clock;


    //EKSPERIMENT
    //theRoom2003.saveToFile("C:/Users/user N/Desktop/room.txt");
    theRoom2003.clear();
    //theRoom2003.loadFromFile("C:/Users/user N/Desktop/room.txt");
    //theRoom2003.loadFromFile("Resources/Rooms/fartRoom.txt");

    roomEditor.setRoomPtr(&theRoom2003);
    coolerRoomEditor.setRoomPtr(&theRoom2003);

    //load scripts
    game.loadScripts();

    //std::cout << w1.wallInfoToString() + "\n";
    //splitStringToArgs("50.000000,150.000000,210.000000,210.000000,0,255,255,");

    std::string cinTest = "";
    //bool cinTestReady = false; //TODO: ukloniti
                                 //zapravo ne, nek ostane za
                                 //uspomenu

    //std::cout << game.entityDataToString(1, game.m_registry) << std::endl;

    std::string testEntityData = "111011(Resources/Textures/testSprite.png,100.000000,100.000000,)(0.000000,0.000000,10.000000,10.000000,80.000000,80.000000,)(HAS_MOVEMENT)()(0.000000,0.000000,150.000000,66.000000,50.000000,50.000000,)(0.000000,0.000000,150.000000,66.000000,25.000000,200.000000,1,)";
    auto testStringVec = splitStringToEntityData(testEntityData);


    std::cout << "running main loop \n";

    while (window.isOpen())
    {
        
        game.dt = clock.restart().asSeconds();

        sf::Event event;
        window.clear(game.testColor);

        entity_count_text.setString("Entities: " + std::to_string(game.game_entityCount));
        window.draw(entity_count_text);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::L))
        {
            g.listAllValues();
            game.printData();
        }

        /*
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::C))
        {
            //std::cout << "getting input...\n";
            //window.setActive(false);
            //std::cin >> cinTest;
            game.addEmptyEntity();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
            game.deleteEntity(entity_count);
        }
        */
        
        //window.draw(s1);
        //window.draw(s2);
        // nek ostanu, za uspomenu...


        game.update(game.dt);
    }

    return 0;
}
