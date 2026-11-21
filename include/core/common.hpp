#ifndef COMMON_HPP
#define COMMON_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <string_view>
#include <random>

#include "raylib.h"
#include "timer.hpp"

namespace Constants{
    inline constexpr int Fps {60};
    inline constexpr int ScreenWidth {1200};
    inline constexpr int ScreenHeight {675};
    inline constexpr float XUnit {ScreenWidth / 100.0f};
    inline constexpr float YUnit {ScreenHeight / 100.0f};

    inline constexpr int maxNameLenght {18};

    inline constexpr int BurgerMaxSize {50}; // numero de elementos no hamburger, por enquanto ta podendo meio que ilimitado
    inline constexpr int HeapMaxSize {8};

    inline constexpr int MaxStamina {10};
    
    inline constexpr int ClientsBeingServed {3};
    inline constexpr int NumOfClients {12};

    inline constexpr int PatianceForRage {3};
    inline constexpr int ValMinPatiance {8};
    inline constexpr int ValMaxPatiance {12};
    inline constexpr int ValMinOrders {-999999999}; // valor usado pra diminuir o range do pedido (a hash passa a servir pra alguma coisa)
    inline constexpr int ValMaxOrders {999999999};

    inline constexpr int GriddleSlots {6};

    inline constexpr double Knuth {0.6180339887498949};

    // perda de stamina pra determinadas ações
    inline constexpr int ChangedIng {1};
    inline constexpr int PickTool {2};
    inline constexpr int FlipBurger {1};
    inline constexpr int sendIngredient {1};
    inline constexpr int CutIngredient {1};
    inline constexpr int SendPile {3};

    inline constexpr int LossPointsPatienceOver {100};
    inline constexpr int PreparedIngredientPoints {0};
    inline constexpr int MajorIngredientPointLoss {7};
    inline constexpr int AverageIngredientPointLoss {2};
    inline constexpr int MinorIngredientPointLoss {1};
    inline constexpr int PerfectBurger {50};
    inline constexpr int MaxPointsIngredient {10};
    inline constexpr int LossPointsPerMoreOrLessIngredients {6};
    inline constexpr int LossPointsAdditionOfDifferentIngredient {10};
    inline constexpr int MaxPointsPerfectPositioningIngredients {5};
    inline constexpr int LossPointsPerIncorrectPositionOfIngredients {3};
    inline constexpr int PointsPerExtraPatience {1};
}

namespace Ingredients{
    inline constexpr char TopBread {'z'};
    inline constexpr char BottomBread {'B'};
    inline constexpr char Ketchup {'k'};
    inline constexpr char Mustard {'m'};
    inline constexpr char Lettuce {'a'};
    inline constexpr char Pickles {'p'};
    inline constexpr char SwissCheese {'s'};
    inline constexpr char CheddarCheese {'q'};
    inline constexpr char Onion {'c'};
    inline constexpr char Tomato {'t'};
    inline constexpr char BurgerMeat {'n'};
    inline constexpr char FriedEgg {'o'};
    inline constexpr char Bacon {'b'};
    inline constexpr char None {'\0'};
}

enum class GameState{
    InGame,
    MainMenu,
    PauseMenu,
    HowToPlay,
    History,
    Options,
    Credits,
    PerformanceReport
};

enum class GameplayState{
    MainScreen,
    LeftScreen,
    RightScreen
};

enum class HandTool{
    Hand,
    Spatula,
    Knife
};

enum class IngredientState{
    Bottle,     // para ketchup e mostarda
    NeedPreparation,
    HalfPrepared, // pra hamburgueres que precisam ser virados
    HalfPreparedFlipped,
    Prepared,
    Burnt,
    Rotten     // pra quando o perecivel estraga 
};

namespace BigCounterTops{
    enum Id{
        SwissBlock,
        CheddarBlock,
        Onion,
        Tomato,
        Count
    };
}

namespace Bottles{
    enum Id{
        Ketchup,
        Mustard,
        Count
    };
}

namespace Breads{
    enum Id{
        TopBread,
        BottomBread,
        Count
    };
}

namespace Clients{
    enum Id{
        HollowKnight,
        //Porrento,
        Natan,
        Marco,
        LonelinessAndDespair,
        Rona,
        Borges,
        Risadinhas,
        Count
    };
    enum Pos{
        Left,
        Center,
        Right
    };
}

namespace CounterTops{
    enum Id{
        Lettuce,
        Pickles,
        SwissCheese,
        CheddarCheese,
        Onion,
        Tomato,
        Count
    };
}

namespace CuttingBoard{
    enum Id{
        Board,
        Pile,
        Count
    };
}

namespace Perishables{
    enum Id{
        Meat,
        Bacon,
        FriedEgg,
        Count
    };
}

namespace Plates{
    enum Id{
        Left,
        Center,
        Right,
        Count
    };
}

/* Structs básicas para o jogo (ingredientes, pedidos, pessoas, etc) */
struct Order{
    int code {};
    std::string order {};
};

struct Ingredient{
    char ingredient {};       // Salva qual ingrediente é
    IngredientState state {}; // salva o estado (precisa ser preparado, parcialmente preparado, está pronto, está preparado)
    int remainingTurns {};    // Salva o tempo para estragar se o ingrediente é perecivel
    int remainingCuts {};     // Salva o numero de vezes que ainda dá para cortar determinado ingrediente
};

struct Client{
    Order order {};
    int patience {};
    int id {};
    double timeOfDeliver {}; // basicamente um tempo que ele ainda fica depois de receber a entrega e fica felizinho
    bool valid {true};
};

struct HistoryEntry{
    std::string name {};
    int points {};
};

#endif
