// enemy.cpp
// Team MAO
#include "enemy.h"
#include <vector>

Enemy Enemy::generate(int level) {
    static const std::vector<std::string> names = {
        "Forest Goblin", "Dire Wolf", "Giant Spider", "Bandit Poacher",
        "Angry Treant", "Orc Brute", "Forest Wraith", "Dark Elf Ranger"};

    bool boss = (level % 5 == 0);
    double mult = boss ? 1.5 : 1.0;

    std::string name = names[randRange(0, static_cast<int>(names.size()) - 1)];
    if (boss) name = "BOSS " + name;

    int hp      = static_cast<int>((60 + 15 * level) * mult);
    int attack  = static_cast<int>((10 + 3 * level) * mult);
    int defense = static_cast<int>((1 + level / 2) * mult);
    int gold    = static_cast<int>((randRange(10, 20) + 5 * level) * (boss ? 2.0 : 1.0));
    int xp      = static_cast<int>((15 + 8 * level) * (boss ? 2.0 : 1.0));

    return Enemy(name, hp, attack, defense, gold, xp);
}

Enemy Enemy::generateCaveTroll(int caveWave) {
    static const std::vector<std::string> trollNames = {
        "Cave Troll", "Mossback Troll", "Stoneclub Troll", "Deep Troll", "Barrow Troll"};

    bool boss = (caveWave % 5 == 0);
    double mult = boss ? 1.35 : 1.0;

    std::string name = trollNames[randRange(0, static_cast<int>(trollNames.size()) - 1)];
    if (boss) name = "BOSS " + name + " Chieftain";

    // Mid-game tuning: sits around forest waves 4-8 in difficulty.
    int hp      = static_cast<int>((115 + 14 * caveWave) * mult);
    int attack  = static_cast<int>((17 + 2 * caveWave) * mult);
    int defense = static_cast<int>((3 + caveWave / 3) * mult);
    int gold    = static_cast<int>((randRange(22, 35) + 6 * caveWave) * (boss ? 1.8 : 1.0));
    int xp      = static_cast<int>((30 + 9 * caveWave) * (boss ? 1.8 : 1.0));

    return Enemy(name, hp, attack, defense, gold, xp);
}

EnemyAction Enemy::chooseAction() const {
    int roll = randRange(1, 100);
    if (roll <= 60) return EnemyAction::Attack;
    if (roll <= 85) return EnemyAction::HeavyAttack;
    return EnemyAction::Defend;
}
