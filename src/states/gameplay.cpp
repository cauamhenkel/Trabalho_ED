#include "gameplay.hpp"

/* Funções lógicas */
void initializeGameplayButtons(GameplayButtons& buttons, GameplayAssets& assets){
    // Inicializa botoes da tela principal
    initializeBreads(buttons.breads, assets);
    initializeBottles(buttons.bottles, assets);
    initializeCounterTops(buttons.counterTops, assets);
    initializeDeliverBells(buttons.deliverBells, assets);
    initializePerishablePiles(buttons.perishables, assets);
    initializePlates(buttons.plates, assets);
    initializeTrash(buttons.trash, assets);

    // Inicializa botões da tela da esquerda
    initializeFridge(buttons.fridge, assets);
    initializeGriddle(buttons.griddle, assets);
    initializeSpatulaHolder(buttons.spatulaHolder, assets);

    // Inicializa os botões da tela da direita
    initializeBigCounterTops(buttons.bigCounterTops, assets);
    initializeCuttingBoard(buttons.cuttingBoard, assets);
    initializeKnifeHolder(buttons.knifeHolder, assets);
}

void logFileAppendAvlStuff(std::ofstream& logFile, const Orders& orders){
    logFile<<"AVL operations in game: \n"<<
    "\tTotal comparisons: "<<orders.comparisons<<
    "\tTotal searches: "<<orders.searches<<
    "\tAverage comparisons per search: ";
    if(orders.searches==0){
        logFile<<0;
    }
    else{
        logFile<<(double)orders.comparisons/(double)orders.searches;
    }
    logFile<<"\n\tTotal time searching: "<<orders.time<<"\n\n";
}

void logFileAppendHashStuff(std::ofstream& logFile, HashMap& map){
    double hitRate;
    if(map.hits+map.misses==0){
        hitRate=0;
    }
    else{
        hitRate=(double)map.hits/(double)(map.hits+map.misses);
        hitRate*=100;
    }
    double lambda;
    if(map.size==0){
        lambda=0;
    }
    else{
        lambda=(double)map.elements/(double)map.size;
    }

    logFile<<"Hash operations in game: \n"<<
    "\tHits: "<<map.hits<<'\n'<<
    "\tMisses: "<<map.misses<<'\n'<<
    "\tHit Rate: "<<hitRate<<"%\n"<<
    "\tCollision Factor (λ): "<<lambda<<'\n'<<
    "\tCollisions: "<<map.collisions<<'\n';
}

void initializeGameplayStructs(GameData& gameData, std::ofstream& logFile){
    gameData.orders.comparisons=0;
    gameData.orders.searches=0;
    gameData.orders.time=0;
    gameData.cache.destroy();
    gameData.clients.destroy();
    timer_iniciar(&gameData.totalSecondsOfGamplay);
    timer_iniciar(&gameData.secondsInAFrame);

    gameData.cache.init(101, hash);

    std::random_device rd;
    std::mt19937 rng=seedAvlGenerator(rd());
    std::uniform_int_distribution<int> patience(Constants::ValMinPatiance, Constants::ValMaxPatiance);
    std::uniform_int_distribution<int> clientIds(0, Clients::Id::Count - 1);
    generateQueueOfClients(gameData.clients, rng, patience, clientIds, Constants::NumOfClients, gameData.orders, gameData.cache);

    logFileAppendAvlStuff(logFile, gameData.orders);
    logFileAppendHashStuff(logFile, gameData.cache);

    // Inicia os 3 primeiros clientes
    for(int i=0; i < Constants::ClientsBeingServed; i++){
        moveNextClientToCurrent(gameData.clients, gameData.currentClients, i);
    }

    // sei la
    for (int i {0} ; i < Plates::Count ; ++i){
        gameData.checkers[i].destroy();
        gameData.checkers[i].init(101);
    }

    for (int i {0} ; i < Plates::Count ; ++i){
        gameData.burgers[i].destroy();
    }

    // inicia os potes de molho
    for (int i {0} ; i < Bottles::Count ; ++i){
        gameData.bottleOnPlace[i] = true;
    }

    for (int i {0} ; i < Perishables::Count ; ++i){
        gameData.perishablePiles[i].initialize(Constants::HeapMaxSize);
    }

    // coisa da tela esquerda
    // reseta a chapa
    for (int i {0} ; i < Constants::GriddleSlots ; ++i){
        gameData.griddle[i].ingredient = Ingredients::None;
    }
    gameData.spatulaHolderOnPlace = true;

    // coisa da tela direita
    gameData.cuttingBoard.ingredient = Ingredients::None;
    gameData.cutPile.destroy();
    gameData.knifeHolderOnPlace = true;

    gameData.ingredientOnHand = {Ingredients::None, IngredientState::Prepared, 0};
    gameData.tool = HandTool::Hand;
    gameData.stamina = Constants::MaxStamina;
    gameData.points = 0;

    // inicializando aqui por enquanto, remover depois
    gameData.counterTops[CounterTops::SwissCheese] = 3;
    gameData.counterTops[CounterTops::CheddarCheese] = 5;
    gameData.counterTops[CounterTops::Onion] = 7;
    gameData.counterTops[CounterTops::Tomato] = 2;

    gameData.perishablePiles[Perishables::Meat].insert({Ingredients::BurgerMeat, IngredientState::Prepared, 5});
    gameData.perishablePiles[Perishables::Meat].insert({Ingredients::BurgerMeat, IngredientState::Prepared, 3});
    gameData.perishablePiles[Perishables::Meat].insert({Ingredients::BurgerMeat, IngredientState::Prepared, 6});
    gameData.perishablePiles[Perishables::Meat].insert({Ingredients::BurgerMeat, IngredientState::Prepared, 2});
    gameData.perishablePiles[Perishables::Meat].insert({Ingredients::BurgerMeat, IngredientState::Prepared, 4});

    gameData.perishablePiles[Perishables::FriedEgg].insert({Ingredients::FriedEgg, IngredientState::Prepared, 2});
    gameData.perishablePiles[Perishables::FriedEgg].insert({Ingredients::FriedEgg, IngredientState::Prepared, 4});
    gameData.perishablePiles[Perishables::FriedEgg].insert({Ingredients::FriedEgg, IngredientState::Prepared, 3});

    gameData.perishablePiles[Perishables::Bacon].insert({Ingredients::Bacon, IngredientState::Prepared, 5});
    gameData.perishablePiles[Perishables::Bacon].insert({Ingredients::Bacon, IngredientState::Prepared, 3});
    gameData.perishablePiles[Perishables::Bacon].insert({Ingredients::Bacon, IngredientState::Prepared, 4});
}

void processGameplay(Game& game){
    double time=timer_parar(&game.gameData.secondsInAFrame);
    if (IsKeyPressed(KEY_TAB)){
        changeGameState(game, GameState::PauseMenu);
        return; // pausou: o resto do quadro (cliques, etc.) não deve ser processado
    }
    //////////////////////////////////////////////////////////////////////////
    if (IsKeyPressed(KEY_P)){
        game.gameData.passTurn = true;
    }
    /////////////////////////////////////////////////////////////////////
    // processa só as coisas dessa tela
    switch (game.gameData.currentScreen){
    case GameplayState::MainScreen:
        processMainScreen(game);
        break;
    case GameplayState::LeftScreen:
        processLeftScreen(game);
        break;
    case GameplayState::RightScreen:
        processRightScreen(game);
        break;
    }

    if (game.gameData.stamina<=0){
        game.gameData.passTurn=true;
    }

    for (int i {0} ; i < Constants::ClientsBeingServed ; ++i){
        Client& c {game.gameData.currentClients[i]};
        if (c.timeOfDeliver > 0){
            c.timeOfDeliver -= time;
            if (c.timeOfDeliver <= 0){
                moveNextClientToCurrent(game.gameData.clients, game.gameData.currentClients, i);
                std::cout<<"[debug] cliente "<<i<<" trocado -> pedido "<<c.order.code<<" ("<<c.order.order<<") valid="<<c.valid<<'\n';
            }
        }
    }
    timer_iniciar(&game.gameData.secondsInAFrame);

    // calcula todas as coisas de quando se passa um turno
    if (game.gameData.passTurn){
        passTurn(game);
        game.gameData.passTurn = false;
    }

    // parte para encerrar o jogo
    bool endGame {true};
    for (int i {0} ; i < Constants::ClientsBeingServed ; ++i){
        if (game.gameData.currentClients[i].valid){
            endGame = false;
        }
    }
    if (endGame){
        game.gameState = GameState::PerformanceReport;
        game.performanceReportInfo.editingName = false;
        game.performanceReportInfo.name.clear();
        game.performanceReportInfo.timeAccumulator = 0.0f;
    }
}

void passTurn(Game& game){
    // logica dos clientes
    for(int i=0; i<Constants::ClientsBeingServed; i++){
        game.gameData.currentClients[i].patience--;
        
        if(game.gameData.currentClients[i].patience<=0){
            moveNextClientToCurrent(game.gameData.clients, game.gameData.currentClients, i);
        }
    }
    // Lógica pra passar o turno na chapa
    Ingredient* griddleSlots {game.gameData.griddle};
    for (int i {0} ; i < Constants::GriddleSlots ; ++i){
        if (griddleSlots[i].remainingTurns > 0){
            --griddleSlots[i].remainingTurns;
        }
        if (griddleSlots[i].remainingTurns <= 0){
            griddleSlots[i].state = getNewState(griddleSlots[i]);
            griddleSlots[i].remainingTurns = getRemainingTurns(griddleSlots[i]);
        }
    }

    // Lógica para passar o turno na heap
    MinHeap* heaps {game.gameData.perishablePiles};
    for (int i {0} ; i < Perishables::Count ; ++i){
        for (int j {heaps[i].size - 1} ; j >= 0 ; --j){
            if (heaps[i].arr[j].remainingTurns > 0){
                --(heaps[i].arr[j].remainingTurns);
            }
            if (heaps[i].arr[j].remainingTurns <= 0){
                heaps[i].arr[j].state = IngredientState::Rotten;
            }
        }   
    }
}

/* Funções gráficas */
void initializeGameplayAssets(GameplayAssets& assets){
    std::string path {"../assets/gameplay_assets/sprites/"};

    // geral
    assets.arrow = LoadTexture((path + "Arrow.png").c_str());
    assets.background = LoadTexture((path + "Background.png").c_str());
    assets.counter = LoadTexture((path + "Counter.png").c_str());
    assets.trash = LoadTexture((path + "Trash.png").c_str());
    assets.wallBackground = LoadTexture((path + "Wall_background.png").c_str());

    // tela principal
    assets.plate = LoadTexture((path + "Plate.png").c_str());
    assets.breads[Breads::TopBread] = LoadTexture((path + "Top_bread_window.png").c_str());
    assets.breads[Breads::BottomBread] = LoadTexture((path + "Bottom_bread_window.png").c_str());

    assets.bell = LoadTexture((path + "Bell.png").c_str());
    assets.speechBubble = LoadTexture((path + "Speech_bubble.png").c_str());

    // tela da esquerda
    assets.griddle = LoadTexture((path + "Griddle.png").c_str());
    assets.hightlight = LoadTexture((path + "Highlight.png").c_str());
    assets.spatulaHolder = LoadTexture((path + "Spatula_holder.png").c_str());
    
    // tela da direita
    assets.board = LoadTexture((path + "Board.png").c_str());
    assets.knifeHolder = LoadTexture((path + "Knife_holder.png").c_str());

    // um monte de coisa de varios lugares

    std::string clientsPath {"../assets/gameplay_assets/sprites/clients/"};

    assets.clients[Clients::HollowKnight].happy = LoadTexture((clientsPath + "Happy_hollow_knight.png").c_str());
    assets.clients[Clients::HollowKnight].normal = LoadTexture((clientsPath + "Hollow_knight.png").c_str());
    assets.clients[Clients::HollowKnight].angry = LoadTexture((clientsPath + "Angry_hollow_knight.png").c_str());

    assets.clients[Clients::Natan].happy = LoadTexture((clientsPath + "Happy_natan.png").c_str());
    assets.clients[Clients::Natan].normal = LoadTexture((clientsPath + "Natan.png").c_str());
    assets.clients[Clients::Natan].angry = LoadTexture((clientsPath + "Angry_natan.png").c_str());

    assets.clients[Clients::Marco].happy = LoadTexture((clientsPath + "Happy_marco.png").c_str());
    assets.clients[Clients::Marco].normal = LoadTexture((clientsPath + "Marco.png").c_str());
    assets.clients[Clients::Marco].angry = LoadTexture((clientsPath + "Angry_marco.png").c_str());

    assets.clients[Clients::LonelinessAndDespair].happy = LoadTexture((clientsPath + "Happy_loneliness_and_deapair.png").c_str());
    assets.clients[Clients::LonelinessAndDespair].normal = LoadTexture((clientsPath + "Loneliness_and_deapair.png").c_str());
    assets.clients[Clients::LonelinessAndDespair].angry = LoadTexture((clientsPath + "Angry_loneliness_and_deapair.png").c_str());

    assets.clients[Clients::Rona].happy = LoadTexture((clientsPath + "Happy_rona.png").c_str());
    assets.clients[Clients::Rona].normal = LoadTexture((clientsPath + "Rona.png").c_str());
    assets.clients[Clients::Rona].angry = LoadTexture((clientsPath + "Angry_rona.png").c_str());

    assets.clients[Clients::Borges].normal = LoadTexture((clientsPath + "Borges.png").c_str());
    assets.clients[Clients::Borges].happy = LoadTexture((clientsPath + "Happy_borges.png").c_str());
    assets.clients[Clients::Borges].angry = LoadTexture((clientsPath + "Angry_borges.png").c_str());

    assets.clients[Clients::Risadinhas].normal = LoadTexture((clientsPath + "Risadinhas.png").c_str());
    assets.clients[Clients::Risadinhas].happy = LoadTexture((clientsPath + "Happy_risadinhas.png").c_str());
    assets.clients[Clients::Risadinhas].angry = LoadTexture((clientsPath + "Angry_risadinhas.png").c_str());

    std::string cTopPath {"../assets/gameplay_assets/sprites/counter_tops/"};

    assets.counterTops[CounterTopsTex::Empty] = LoadTexture((cTopPath + "Empty.png").c_str());
    assets.counterTops[CounterTopsTex::Lettuce] = LoadTexture((cTopPath + "Lettuce.png").c_str());
    assets.counterTops[CounterTopsTex::Pickles] = LoadTexture((cTopPath + "Pickles.png").c_str());
    assets.counterTops[CounterTopsTex::HalfSwissCheese] = LoadTexture((cTopPath + "Half_swiss_cheese.png").c_str());
    assets.counterTops[CounterTopsTex::FullSwissCheese] = LoadTexture((cTopPath + "Full_swiss_cheese.png").c_str());
    assets.counterTops[CounterTopsTex::HalfCheddarCheese] = LoadTexture((cTopPath + "Half_cheddar_cheese.png").c_str());
    assets.counterTops[CounterTopsTex::FullCheddarCheese] = LoadTexture((cTopPath + "Full_cheddar_cheese.png").c_str());
    assets.counterTops[CounterTopsTex::HalfOnion] = LoadTexture((cTopPath + "Half_onion.png").c_str());
    assets.counterTops[CounterTopsTex::FullOnion] = LoadTexture((cTopPath + "Full_onion.png").c_str());
    assets.counterTops[CounterTopsTex::HalfTomato] = LoadTexture((cTopPath + "Half_tomato.png").c_str());
    assets.counterTops[CounterTopsTex::FullTomato] = LoadTexture((cTopPath + "Full_tomato.png").c_str());

    assets.bigCounterTops[BigCounterTopsTex::SwissBlock] = LoadTexture((cTopPath + "Swiss_cheese_block.png").c_str());
    assets.bigCounterTops[BigCounterTopsTex::CheddarBlock] = LoadTexture((cTopPath + "Cheddar_cheese_block.png").c_str());
    assets.bigCounterTops[BigCounterTopsTex::Tomato] = LoadTexture((cTopPath + "Tomato.png").c_str());
    assets.bigCounterTops[BigCounterTopsTex::Onion] = LoadTexture((cTopPath + "Onion.png").c_str());

    std::string fridgesPath {"../assets/gameplay_assets/sprites/fridges/"};

    assets.fridges[Perishables::Meat].normal = LoadTexture((fridgesPath + "Close_meat.png").c_str());
    assets.fridges[Perishables::Meat].hovered = LoadTexture((fridgesPath + "Open_meat.png").c_str());
    assets.fridges[Perishables::Meat].pressed = LoadTexture((fridgesPath + "Open_meat.png").c_str());

    assets.fridges[Perishables::Bacon].normal = LoadTexture((fridgesPath + "Close_bacon.png").c_str());
    assets.fridges[Perishables::Bacon].hovered = LoadTexture((fridgesPath + "Open_bacon.png").c_str());
    assets.fridges[Perishables::Bacon].pressed = LoadTexture((fridgesPath + "Open_bacon.png").c_str());

    assets.fridges[Perishables::FriedEgg].normal = LoadTexture((fridgesPath + "Close_egg.png").c_str());
    assets.fridges[Perishables::FriedEgg].hovered = LoadTexture((fridgesPath + "Open_egg.png").c_str());
    assets.fridges[Perishables::FriedEgg].pressed = LoadTexture((fridgesPath + "Open_egg.png").c_str());

    std::string ingPath {"../assets/gameplay_assets/sprites/ingredients/"};

    assets.ingredients[IngredientsTex::TopBread] = LoadTexture((ingPath + "Top_bread.png").c_str());
    
    assets.ingredients[IngredientsTex::BottomBread] = LoadTexture((ingPath + "Bottom_bread.png").c_str());
    assets.ingResizes[IngredientsTex::BottomBread] = {0.8f, 0.3f, 0.0f};
    
    assets.ingredients[IngredientsTex::KetchupBottle] = LoadTexture((ingPath + "Ketchup_bottle.png").c_str());
    assets.ingResizes[IngredientsTex::KetchupBottle] = {0.5f, 0.2f, 0.0f};
    assets.ingredients[IngredientsTex::Ketchup] = LoadTexture((ingPath + "Ketchup.png").c_str());
    assets.ingResizes[IngredientsTex::Ketchup] = {0.8f, 0.1f, 0.1f};

    assets.ingredients[IngredientsTex::MustardBottle] = LoadTexture((ingPath + "Mustard_bottle.png").c_str());
    assets.ingResizes[IngredientsTex::MustardBottle] = {0.5f, 0.2f, 0.0f};
    assets.ingredients[IngredientsTex::Mustard] = LoadTexture((ingPath + "Mustard.png").c_str());
    assets.ingResizes[IngredientsTex::Mustard] = {0.8f, 0.1f, 0.1f};

    assets.ingredients[IngredientsTex::Lettuce] = LoadTexture((ingPath + "Lettuce.png").c_str());
    assets.ingResizes[IngredientsTex::Lettuce] = {1.0f, 0.1f, 0.0f};
    
    assets.ingredients[IngredientsTex::Pickles] = LoadTexture((ingPath + "Pickles.png").c_str());
    assets.ingResizes[IngredientsTex::Pickles] = {0.6f, 0.1f, 0.0f};
    
    assets.ingredients[IngredientsTex::SwissBlock] = LoadTexture((ingPath + "Swiss_block.png").c_str());
    assets.ingredients[IngredientsTex::SwissCheese] = LoadTexture((ingPath + "Swiss_cheese.png").c_str());
    assets.ingResizes[IngredientsTex::SwissCheese] = {0.9f, 0.1f, -0.2f};

    assets.ingredients[IngredientsTex::CheddarBlock] = LoadTexture((ingPath + "Cheddar_block.png").c_str());
    assets.ingredients[IngredientsTex::CheddarCheese] = LoadTexture((ingPath + "Cheddar_cheese.png").c_str());
    assets.ingResizes[IngredientsTex::CheddarCheese] = {0.9f, 0.1f, -0.2f};

    assets.ingredients[IngredientsTex::Onion] = LoadTexture((ingPath + "Onion.png").c_str());
    assets.ingredients[IngredientsTex::OnionSlice] = LoadTexture((ingPath + "Onion_slice.png").c_str());
    assets.ingResizes[IngredientsTex::OnionSlice] = {0.7f, 0.2f, 0.0f};

    assets.ingredients[IngredientsTex::Tomato] = LoadTexture((ingPath + "Tomato.png").c_str());
    assets.ingredients[IngredientsTex::TomatoSlice] = LoadTexture((ingPath + "Tomato_slice.png").c_str());
    
    assets.ingredients[IngredientsTex::RawMeat] = LoadTexture((ingPath + "Raw_meat.png").c_str());
    assets.ingredients[IngredientsTex::HalfCookedMeat] = LoadTexture((ingPath + "Half_cooked_meat.png").c_str());
    assets.ingredients[IngredientsTex::HalfCookedFlippedMeat] = LoadTexture((ingPath + "Half_cooked_flipped_meat.png").c_str());
    assets.ingredients[IngredientsTex::CookedMeat] = LoadTexture((ingPath + "Cooked_meat.png").c_str());
    assets.ingResizes[IngredientsTex::CookedMeat] = {0.8f, 0.3f, 0.0f};
    assets.ingredients[IngredientsTex::BurntMeat] = LoadTexture((ingPath + "Burnt_meat.png").c_str());
    assets.ingredients[IngredientsTex::RottenMeat] = LoadTexture((ingPath + "Rotten_meat.png").c_str());

    assets.ingredients[IngredientsTex::Egg] = LoadTexture((ingPath + "Egg.png").c_str());
    assets.ingResizes[IngredientsTex::Egg] = {0.5f, 0.2f, 0.0f};
    assets.ingredients[IngredientsTex::RawEgg] = LoadTexture((ingPath + "Raw_egg.png").c_str());
    assets.ingredients[IngredientsTex::FriedEgg] = LoadTexture((ingPath + "Fried_egg.png").c_str());
    assets.ingredients[IngredientsTex::BurntFriedEgg] = LoadTexture((ingPath + "Burnt_fried_egg.png").c_str());
    assets.ingredients[IngredientsTex::RottenFriedEgg] = LoadTexture((ingPath + "Rotten_fried_egg.png").c_str());

    assets.ingredients[IngredientsTex::RawBacon] = LoadTexture((ingPath + "Raw_bacon.png").c_str());
    assets.ingredients[IngredientsTex::Bacon] = LoadTexture((ingPath + "Bacon.png").c_str());
    assets.ingredients[IngredientsTex::BurntBacon] = LoadTexture((ingPath + "Burnt_bacon.png").c_str());
    assets.ingredients[IngredientsTex::RottenBacon] = LoadTexture((ingPath + "Rotten_bacon.png").c_str());
}

void drawGameplay(const Game& game){
    // processa só as coisas dessa tela
    switch (game.gameData.currentScreen){
    case GameplayState::MainScreen:
        drawMainScreen(game);
        break;
    case GameplayState::LeftScreen:
        drawLeftScreen(game);
        break;
    case GameplayState::RightScreen:
        drawRightScreen(game);
        break;
    }
    // desenha o ingrediente na tela e o hud por ultimo
    drawIngredientOnHand(game);
    drawHud(game);
}

void drawIngredientOnHand(const Game& game){
    const Ingredient& hand {game.gameData.ingredientOnHand};
    const IngResize* resizes {game.assets.gameplayAssets.ingResizes};
    if (hand.ingredient != Ingredients::None){
        float widthScale {resizes[getIngredientTexId(hand)].widthScale};
        float width {(float) Constants::XUnit * 7 * widthScale};
        drawIngredient(game.assets.gameplayAssets.ingredients, game.gameData.ingredientOnHand, GetMousePosition(), width);
    }
}

void drawHud(const Game& game){
    int points {game.gameData.points};
    int stamina {game.gameData.stamina};

    float posX {Constants::XUnit};
    float initPosY {Constants::YUnit};
    float texDist {Constants::XUnit / 2.0f};

    Font font {game.assets.generalAssets.font};
    float fontSize {Constants::XUnit * 2};
    float spacing {2};

    DrawTextEx(font, TextFormat("Pontos: %d", points), {posX, initPosY}, fontSize, spacing, RED);
    DrawTextEx(font, TextFormat("Energia: %d", stamina), {posX, initPosY + fontSize + texDist}, fontSize, spacing, RED);
}

void unloadGameplayAssets(GameplayAssets& assets){
    UnloadTexture(assets.arrow);
    UnloadTexture(assets.background);
    UnloadTexture(assets.counter);
    UnloadTexture(assets.plate);
    UnloadTexture(assets.trash);
    UnloadTexture(assets.wallBackground);
    
    UnloadTexture(assets.bell);
    UnloadTexture(assets.speechBubble);

    
    for (int i {0} ; i < Clients::Count ; ++i){
        UnloadTexture(assets.clients[i].happy);
        UnloadTexture(assets.clients[i].normal);
        UnloadTexture(assets.clients[i].angry);
    }

    for (int i {0} ; i < Breads::Count ; ++i){
        UnloadTexture(assets.breads[i]);
    }

    for (int i {0} ; i < IngredientsTex::Count ; ++i){
        UnloadTexture(assets.ingredients[i]);
    }
    for (int i {0} ; i < CounterTopsTex::Count ; i++){
        UnloadTexture(assets.counterTops[i]);
    }

    // tela da esquerda
    UnloadTexture(assets.griddle);
    UnloadTexture(assets.hightlight);
    UnloadTexture(assets.spatulaHolder);

    for (int i {0} ; i < Perishables::Count ; ++i){
        UnloadTexture(assets.fridges[i].normal);
        UnloadTexture(assets.fridges[i].hovered);
        UnloadTexture(assets.fridges[i].pressed);
    }

    // tela da direita
    for (int i {0} ; i < BigCounterTopsTex::Count ; ++i){
        UnloadTexture(assets.bigCounterTops[i]);
    }
    UnloadTexture(assets.board);
    UnloadTexture(assets.knifeHolder);
}
