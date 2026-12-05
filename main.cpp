#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <windows.h>

#include "GameField.h"
#include "TerrainMap.h"
#include "Base.h"
#include "NeutralObject.h"
#include "TreasureChest.h"
#include "Trap.h"
#include "GameFacade.h"

void execCmd(GameFacade& facade, std::string cmd) {
    std::cout << "\n> " << cmd << "\n" << facade.processInput(cmd) << "\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    GameField field(10, 10, 20);
    TerrainMap terrainMap(10, 10);
    Base base(500, 300, 10, 0, 0, 20, 200);

    std::vector<std::unique_ptr<NeutralObject>> neutralObjects;
    auto chest = std::make_unique<TreasureChest>(&base, 100);
    chest->setPosition({5, 6});
    neutralObjects.push_back(std::move(chest));

    auto trap = std::make_unique<Trap>(30);
    trap->setPosition({7, 7});
    neutralObjects.push_back(std::move(trap));

    GameFacade facade(field, terrainMap, base, neutralObjects);

    std::cout << "=== СЦЕНАРИЙ 1: ЛОГИРОВАНИЕ В КОНСОЛЬ В ТЕКСТОВОМ ФОРМАТЕ ===\n";
    execCmd(facade, "set_logger console");
    execCmd(facade, "set_format text");
    execCmd(facade, "create unit infantry at 5,5");
    execCmd(facade, "create unit archer at 6,5");
    execCmd(facade, "move unit 1 to 5,6");
    execCmd(facade, "attack unit 1 target 2");

    std::cout << "\n=== СЦЕНАРИЙ 2: ЛОГИРОВАНИЕ В ФАЙЛ В ФОРМАТЕ JSON ===\n";
    execCmd(facade, "set_logger file game_log.json");
    execCmd(facade, "set_format json");
    execCmd(facade, "build barracks at 3,3");
    execCmd(facade, "research attack_upgrade");

    std::cout << "\n=== СЦЕНАРИЙ 3: УНИЧТОЖЕНИЕ ЮНИТА (ALERT), NULL-ЛОГГЕР И ПОВТОРНОЕ ВКЛЮЧЕНИЕ ===\n";
    execCmd(facade, "set_logger console");
    execCmd(facade, "set_format text");

    execCmd(facade, "attack unit 1 target 2");
    execCmd(facade, "attack unit 1 target 2");
    execCmd(facade, "attack unit 1 target 2");


    execCmd(facade, "set_logger null");
    execCmd(facade, "create unit cavalry at 2,2");

    execCmd(facade, "set_logger console");
    execCmd(facade, "stats");

    std::cout << "\n=== СЦЕНАРИЙ 4: ПЕРЕКЛЮЧЕНИЕ ФОРМАТОВ НА ЛЕТУ (CSV -> TEXT) И OPERATOR<< ===\n";
    execCmd(facade, "set_format csv");
    execCmd(facade, "collect unit 1 from 1");
    execCmd(facade, "set_format text");
    execCmd(facade, "distribute wood to barracks 50");

    std::cout << "\n[Демонстрация operator<<]\n";
    std::cout << base << "\n";
    if (Unit* u1 = field.getUnitById(1)) {
        std::cout << *u1 << "\n";
    }
    if (!neutralObjects.empty()) {
        std::cout << *neutralObjects[0] << "\n";
    }

    std::cout << "\n=== ИНТЕРАКТИВНЫЙ РЕЖИМ (введите 'exit' для выхода) ===\n";
    std::string input;
    while (true) {
        std::cout << "\nКоманда > ";
        if (!std::getline(std::cin, input) || input == "exit") {
            break;
        }
        execCmd(facade, input);
    }

    return 0;
}
