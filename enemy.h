// enemy.h
#include <iostream>
#include "RPG.h"
using namespace std;

class enemy
{
    string name;
    int hp, atk, xpDrop, gDrop;

public:
    friend class RPG;
    enemy(string NAME, int HP, int ATK, int XPdrop, int Gdrop);
    int attack();
    void takeDamage(int dmg);
    void die();
    friend void createGoblin();
    void enemyturn();
    void combat(string Nme);
    ~enemy() {};
};
