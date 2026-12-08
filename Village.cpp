// Village.cpp
// Team MAO
#include "Village.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// ---------- Village: shop & tavern ----------

void runShop(Player& player, ShopState& shop) {
    std::cout << "\n==============================\n"
              << "    OAKHAVEN GENERAL STORE\n"
              << "==============================\n"
              << "\"Welcome, traveler! Take a look.\"\n";

    while (true) {
        std::cout << "\n";
        player.printStats();
        player.printStatus();
        std::cout << "\n\n"
                  << "  1) Potion (+1)                          " << shop.potionPrice()   << "g\n"
                  << "  2) Full Heal                            " << shop.fullHealPrice() << "g\n"
                  << "  3) Sharpen Weapon (+3 ATK)              " << shop.attackPrice()   << "g\n"
                  << "  4) Reinforce Armor (+2 DEF)             " << shop.defensePrice()  << "g\n"
                  << "  5) Vitality (+20 Max HP)                " << shop.vitalityPrice() << "g\n"
                  << "  6) Focus Crystal (+10 Max " << player.resource() << ")"
                  << std::string(std::max<int>(0, 11 - static_cast<int>(player.resource().size())), ' ')
                  << shop.manaPrice() << "g\n"
                  << "  7) " << shop.nextWeaponLabel()
                  << std::string(std::max<int>(0, 37 - static_cast<int>(shop.nextWeaponLabel().size())), ' ')
                  << (shop.weaponTier < 3 ? std::to_string(shop.weaponPrice()) + "g" : "SOLD OUT") << "\n"
                  << "  8) Leave the shop\n";

        int choice = readChoice(1, 8);
        if (choice == 8) return;

        if (choice == 7 && shop.weaponTier >= 3) {
            std::cout << "Your weapon is already tempered to perfection!\n";
            continue;
        }

        int price = 0;
        switch (choice) {
            case 1: price = shop.potionPrice();   break;
            case 2: price = shop.fullHealPrice(); break;
            case 3: price = shop.attackPrice();   break;
            case 4: price = shop.defensePrice();  break;
            case 5: price = shop.vitalityPrice(); break;
            case 6: price = shop.manaPrice();     break;
            case 7: price = shop.weaponPrice();   break;
        }

        if (choice == 2 && player.hp() == player.maxHp()) {
            std::cout << "You're already at full health!\n";
            continue;
        }
        if (!player.spendGold(price)) {
            std::cout << "Not enough gold!\n";
            continue;
        }

        switch (choice) {
            case 1:
                player.addPotion();
                std::cout << "You bought a potion.\n";
                break;
            case 2:
                player.heal(player.maxHp());
                std::cout << "You feel fully restored.\n";
                break;
            case 3:
                player.increaseAttack(3);
                ++shop.attackBought;
                std::cout << "ATK is now " << player.attackStat() << ".\n";
                break;
            case 4:
                player.increaseDefense(2);
                ++shop.defenseBought;
                std::cout << "DEF is now " << player.defenseStat() << ".\n";
                break;
            case 5:
                player.increaseMaxHp(20);
                ++shop.vitalityBought;
                std::cout << "Max HP is now " << player.maxHp() << ".\n";
                break;
            case 6:
                player.increaseMaxMana(10);
                ++shop.manaBought;
                std::cout << "Your " << player.resource() << " pool grows.\n";
                break;
            case 7: {
                double newMult = shop.nextWeaponMult();
                player.setDamageMult(newMult);
                ++shop.weaponTier;
                std::cout << "Your weapon is upgraded! All damage now scales by "
                          << std::fixed << std::setprecision(2) << newMult << "x.\n";
                break;
            }
        }
    }
}

void runTavern(Player& player) {
    static const std::vector<std::string> rumors = {
        "\"Every 5th creature in the Whispering Forest is a towering Boss. Bring potions!\"",
        "\"Trolls roam the Echoing Caves—great for mid-game training and fat pouches of gold.\"",
        "\"Weapon tempering in the shop multiplies all your attack and ability damage!\"",
        "\"Armor won't save foes from Backstab, Fireball, or Smite.\"",
        "\"Five rooms deep in the old dungeon, a boss guards the treasure hoard...\""};

    std::cout << "\n==============================\n"
              << "    THE RUSTY DRAGON TAVERN\n"
              << "==============================\n"
              << "\"Pull up a chair by the hearth, friend.\"\n";

    while (true) {
        std::cout << "\n";
        player.printStatus();
        std::cout << "\n\n"
                  << "  1) Rent a room (Full HP & " << player.resource() << ")     15g\n"
                  << "  2) Listen to local rumors               Free\n"
                  << "  3) Leave the tavern\n";

        int choice = readChoice(1, 3);
        if (choice == 3) return;

        if (choice == 1) {
            if (!player.spendGold(15)) {
                std::cout << "Not enough gold!\n";
                continue;
            }
            player.heal(player.maxHp());
            player.restoreMana();
            std::cout << "You sleep soundly and wake up completely refreshed!\n";
        } else {
            const std::string& line = rumors[randRange(0, static_cast<int>(rumors.size()) - 1)];
            std::cout << "A patron leans in: " << line << "\n";
        }
    }
}

// ---------- Level-up: stat points ----------

// Lets the player spend unspent stat points. Can be left early; points are kept.
void spendStatPoints(Player& player) {
    if (player.statPoints() == 0) {
        std::cout << "You have no stat points to spend.\n";
        return;
    }

    while (player.statPoints() > 0) {
        std::cout << "\n--- Level " << player.level() << ": "
                  << player.statPoints() << " stat point(s) available ---\n";
        player.printStats();
        std::cout << "  1) Vitality  (+10 Max HP)\n"
                  << "  2) Strength  (+2 ATK)\n"
                  << "  3) Toughness (+1 DEF)\n"
                  << "  4) Focus     (+5 Max " << player.resource() << ")\n"
                  << "  5) Save the remaining points for later\n";

        int choice = readChoice(1, 5);
        if (choice == 5) return;

        player.spendStatPoint();
        switch (choice) {
            case 1:
                player.increaseMaxHp(10);
                std::cout << "Max HP is now " << player.maxHp() << ".\n";
                break;
            case 2:
                player.increaseAttack(2);
                std::cout << "ATK is now " << player.attackStat() << ".\n";
                break;
            case 3:
                player.increaseDefense(1);
                std::cout << "DEF is now " << player.defenseStat() << ".\n";
                break;
            case 4:
                player.increaseMaxMana(5);
                std::cout << "Your " << player.resource() << " pool grows.\n";
                break;
        }
    }
    std::cout << "\nAll stat points spent.\n";
}
