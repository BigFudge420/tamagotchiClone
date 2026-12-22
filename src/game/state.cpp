#include "./state.h"

static Screen screen = Screen::START;
static MainMenuOption menuOption = MainMenuOption::NEW_GAME;
static Action action = Action::NONE;
static bool staleScreen = true;

void screenTransition(Screen newScreen) {
    if (screen != newScreen)
        screen = newScreen;
    staleScreen = true;
}
bool getStale(void) { return staleScreen; }
void setStale(bool val) { staleScreen = val; }

Action &getAction() { return action; }
MainMenuOption &getMenuOption() { return menuOption; }
Screen getScreen(void) { return screen; }
