// game.cpp
// Team MAO
// Legend of Oakhaven - main entry point

#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include "Areas.h"
#include "Player.h"
#include "Village.h"

// Writes the player's progress to save.txt.
// Lines: name, class, level, hp, xp, gold, location, then (v2 data)
//   maxHp attack defense maxMana damageMult statPoints potions
//   attackBought defenseBought vitalityBought manaBought weaponTier
//   wave caveWave defeated totalGold totalXp
static void saveGame(const Player& p, const ShopState& shop, const Progress& prog) {
    std::ofstream out("save.txt");
    if (!out) {
        std::cout << "Error: Could not save game!\n";
        return;
    }
    out << p.name() << '\n'
        << p.className() << '\n'
        << p.level() << '\n'
        << p.hp() << '\n'
        << p.xp() << '\n'
        << p.gold() << '\n'
        << "Oakhaven" << '\n'
        << p.maxHp() << ' ' << p.attackStat() << ' ' << p.defenseStat() << ' '
        << p.maxMana() << ' ' << p.damageMult() << ' ' << p.statPoints() << ' '
        << p.potions() << '\n'
        << shop.attackBought << ' ' << shop.defenseBought << ' ' << shop.vitalityBought << ' '
        << shop.manaBought << ' ' << shop.weaponTier << '\n'
        << prog.wave << ' ' << prog.caveWave << ' ' << prog.defeated << ' '
        << prog.totalGold << ' ' << prog.totalXp << '\n';
    out.flush();
    if (!out) {
        std::cout << "Error: Could not save game!\n";
        return;
    }
    std::cout << "Game saved successfully!\n";
}

// Reads save.txt and rebuilds a Player (plus shop and progress) from it.
static std::optional<Player> loadGame(ShopState& shop, Progress& prog) {
    std::ifstream in("save.txt");
    if (!in) {
        std::cout << "No save file found!\n";
        return std::nullopt;
    }

    std::string name, className, location;
    int level, hp, xp, gold;
    std::getline(in, name);
    std::getline(in, className);
    in >> level >> hp >> xp >> gold;
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(in, location);

    if (in.fail()) {
        std::cout << "Error: Save file is corrupted!\n";
        return std::nullopt;
    }

    // Upgrade data (missing in old saves).
    int maxHp, atk, def, maxMana, statPts, potions;
    double dmgMult;
    ShopState s;
    Progress pr;
    in >> maxHp >> atk >> def >> maxMana >> dmgMult >> statPts >> potions
       >> s.attackBought >> s.defenseBought >> s.vitalityBought >> s.manaBought >> s.weaponTier
       >> pr.wave >> pr.caveWave >> pr.defeated >> pr.totalGold >> pr.totalXp;
    bool hasUpgrades = !in.fail();

    for (const ClassDef& d : allClasses()) {
        if (d.name == className) {
            Player p(name, d);
            p.restore(level, xp, gold, hp);
            if (hasUpgrades) {
                p.restoreStats(maxHp, atk, def, maxMana, dmgMult, statPts, potions);
                p.setHp(hp);   // clamp against the restored max HP
                shop = s;
                prog = pr;
            } else {
                std::cout << "(Old save format: upgrades were not stored, stat points refunded.)\n";
            }
            std::cout << "Game loaded successfully!\n";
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

    ShopState shop;
    Progress prog;

    std::optional<Player> loaded;
    if (start == 2) {
        loaded = loadGame(shop, prog);
        if (!loaded) std::cout << "Starting a new game instead.\n";
    }
    Player player = loaded ? *loaded : newGame();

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
                  << "  5) Enter the Old Dungeon (Boss fight)\n"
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
                saveGame(player, shop, prog);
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
