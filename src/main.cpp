#include <iostream>

#include "../vendor/SDL/include/SDL3/SDL.h"
#include "../vendor/SDL/include/SDL3/SDL_main.h"

#include "InputManager.hpp"
#include "MenuManager.hpp"
#include "IniHandler.hpp"
#include "FontHandler.hpp"
#include "SaveHandler.hpp"

int main(int argc, char** argv) {
  #ifdef DEBUG
    SDL_SetHint(SDL_HINT_LOGGING, "debug");
  #endif
  IniHandler menu_ini_handler = IniHandler();
  if (!menu_ini_handler.load("menu.ini", false)) {
    SDL_Log("Could not load menu.ini");
    return 1;
  }

  std::string argument = "";
  if (argc > 1) {
    argument = std::string(argv[1]);
  }
  if (argument == "/Default") {
    menu_ini_handler.setValue("general", "firsttime", "0");
  } else if (argument == "/FirstTime") {
    menu_ini_handler.setValue("general", "firsttime", "1");
  } else {
    SDL_Log("Please provide either /FirstTime or /Default as argument");
    #ifdef DEBUG
      menu_ini_handler.setValue("general", "firsttime", "1");
    #else
      return 2;
    #endif
  }

  IniHandler game_ini_handler = IniHandler();
  if (!game_ini_handler.load("game.ini", false)) {
    SDL_Log("Could not load game.ini");
    return 3;
  }

  IniHandler static_ini_handler = IniHandler();
  if (!static_ini_handler.load("static.ini", true)) {
    SDL_Log("Could not load static.ini");
    return 4;
  }

  if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
    SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
    return 5;
  }

  SDL_Window * window = NULL;
  SDL_Renderer * renderer = NULL;
  if (!SDL_CreateWindowAndRenderer("London Racer", 640, 480, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY, &window, &renderer)) {
    SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
    SDL_Quit();
    return 6;
  }

  SDL_SetRenderVSync(renderer, SDL_RENDERER_VSYNC_ADAPTIVE);
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
  SDL_SetRenderLogicalPresentation(renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX);

  // Load fonts
  if (!FontHandler::getInstance()->load()) {
    SDL_Log("Could not load fonts");
    return 7;
  }

  SaveHandler save_handler;
  if (!save_handler.load()) {
    SDL_Log("Could not load save data");
    save_handler.create("Player");
    save_handler.write();
  } else {
    SDL_Log("Loaded save data");
  }

  InputManager input_manager = InputManager(renderer);
  MenuManager menu_manager = MenuManager(&menu_ini_handler, &game_ini_handler, &static_ini_handler, &save_handler);

  bool running = true;
  Action action;
  while (running) { 
    std::vector<Input> inputs = input_manager.getInputs();
    action = menu_manager.update(inputs);
    if (action == Action::QUIT || action == Action::START) {
      running = false;
      break;
    }

    // Clear the screen
    SDL_RenderClear(renderer);
    menu_manager.draw(renderer);

    // Make the borders black when window is resized to a different aspect ratio
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderPresent(renderer);
  }

  // Save the 2 ini files and the save data which the menu edits
  menu_ini_handler.write();
  game_ini_handler.write();
  save_handler.write();

  // Cleanup
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}