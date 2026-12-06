#include <cstdlib>
#include <ctime>
#include "Game.h"
#include "ConsoleUI.h"

int main()
{
    srand(time(nullptr));
    Game game;
    ConsoleUI ui(game);
    ui.run();
    return 0;
}
