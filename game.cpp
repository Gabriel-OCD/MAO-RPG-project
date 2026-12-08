// game.cpp
// Team MAO
// Legend of Oakhaven - main entry point
// Build: g++ -std=c++17 -Wall -Wextra -o game game.cpp RPG.cpp Dungeon.cpp enemy.cpp Character.cpp Player.cpp Combat.cpp

#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include "RPG.h"
#include "Combat.h"

// Writes the player's progress to save.txt using the RPG class.
static void saveGame(const Player& p) {
    RPG rpg;
    rpg.setName(p.name());
    rpg.setClass(p.className());
    rpg.setLevel(p.level());
    rpg.setHP(p.hp());
    rpg.setXP(p.xp());
    rpg.setGold(p.gold());
    rpg.setLocation("Oakhaven");
    rpg.SaveGame();
}

// Reads save.txt (via RPG::LoadGame) and rebuilds a Player from it.
static std::optional<Player> loadGame() {
    RPG rpg;
    if (!rpg.LoadGame()) return std::nullopt;

    for (const ClassDef& def : allClasses()) {
        if (def.name == rpg.getClass()) {
            Player p(rpg.getName(), def);
            p.restore(rpg.getLevel(), rpg.getXP(), rpg.getGold(), rpg.getHP());
            return p;
        }
    }
    std::cout << "Save file has an unknown class.\n";
    return std::nullopt;
}

static Player newGame() {
    std::cout << "Enter your hero's name: ";
    std::string name;
    std::getline(std::cin, name);
    if (name.empty()) name = "Hero";
    return chooseClass(name);
}

int main() {
    std::cout << "=== Legend of Oakhaven ===\n"
              << "  1) New Game\n"
              << "  2) Load Game\n";
    int start = readChoice(1, 2);
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::optional<Player> loaded;
    if (start == 2) {
        loaded = loadGame();
        if (!loaded) std::cout << "Starting a new game instead.\n";
    }
    Player player = loaded ? *loaded : newGame();

    ShopState shop;
    Progress prog;

    std::cout << "\n" << player.name() << " the " << player.className()
              << " arrives in the village of Oakhaven.\n";

    bool quit = false;
    while (!quit && player.isAlive()) {
        std::cout << "\n==============================\n"
                  << "     VILLAGE OF OAKHAVEN\n"
                  << "==============================\n";
        player.printStatus();
        std::cout << "\n\n"
                  << "  1) Visit the general store\n"
                  << "  2) Visit the Rusty Dragon tavern\n"
                  << "  3) Venture into the Whispering Forest (Waves)\n"
                  << "  4) Explore the Echoing Caves (Mid-game Trolls)\n"
                  << "  5) Enter the Old Dungeon (5 rooms: entrance, 3 rooms, boss)\n"
                  << "  6) Spend stat points" << (player.statPoints() > 0
                        ? " (" + std::to_string(player.statPoints()) + " available)" : "") << "\n"
                  << "  7) Check your character\n"
                  << "  8) Save game\n"
                  << "  9) Leave the game\n";

        switch (readChoice(1, 9)) {
            case 1:
                runShop(player, shop);
                break;
            case 2:
                runTavern(player);
                break;
            case 3:
                if (!exploreForest(player, prog)) {
                    std::cout << "\n==============================\n"
                              << "Defeat... " << player.name() << " the " << player.className()
                              << " has fallen in the forest.\n";
                }
                break;
            case 4:
                if (!exploreCaves(player, prog)) {
                    std::cout << "\n==============================\n"
                              << "Defeat... " << player.name() << " the " << player.className()
                              << " was crushed by a troll in the caves.\n";
                }
                break;
            case 5:
                if (!exploreDungeon(player, prog)) {
                    std::cout << "\n==============================\n"
                              << "Defeat... " << player.name() << " the " << player.className()
                              << " perished in the dungeon.\n";
                }
                break;
            case 6:
                spendStatPoints(player);
                break;
            case 7:
                std::cout << "\n";
                player.printStats();
                break;
            case 8:
                saveGame(player);
                break;
            case 9:
                quit = true;
                std::cout << "\nYou leave Oakhaven behind. Farewell!\n";
                break;
        }
    }

    std::cout << "==============================\n"
              << "Class: " << player.className() << "  Level: " << player.level() << "\n"
              << "Enemies defeated: " << prog.defeated << "\n"
              << "Total gold earned: " << prog.totalGold << "\n"
              << "Total XP earned: " << prog.totalXp << "\n"
              << "==============================\n";
    return 0;
}
