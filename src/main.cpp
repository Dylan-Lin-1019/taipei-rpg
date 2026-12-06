#include <cstdlib>
#include <ctime>
#include "Game.h"
#include "ConsoleUI.h"
#include "Storage.h"

int main()
{
    srand(time(nullptr));
    storageInit();
    Game game;
    ConsoleUI ui(game);
    ui.run();
    return 0;
}
