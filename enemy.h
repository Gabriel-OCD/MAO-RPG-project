// enemy.h
#include <iostream>
#include "RPG.h"
using namespace std;

class enemy
{
    string name;
    int hp, atk, xpDrop, gDrop;
    public:
    enemy(string NAME, int HP, int ATK, int XPdrop, int Gdrop);
    void attack();
    void takeDamage(int dmg);
    void die();
    void createGoblin();
    
    ~enemy(){};

};
