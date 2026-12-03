#include <iostream>
#include "rpg.h"
#include "enemy.h"
using namespace std;

class item
{
    string itmNAME, weapon, armour;
    int strMOD = 0, dexMOD = 0, hpMOD = 0, castMOD = 0, manaMOD = 0;
    public:
    item(string name, string type, int str, int dex, int chp, int cast, int mana);
    void BigSword();
    void CookBook();

};
 void item::BigSword()
{
    item BigSword("Big Sword", "Weapon", 5, 0,0,0,0);
    cout<< itmNAME<< " has been crafted."<<endl;
}
void item::CookBook()
{
    item CookBook("CookBook","Weapon", 0,0,0,5,5);
    cout<< itmNAME<< " has been crafted" <<endl;
}


item::item(string name, string type, int str, int dex, int chp, int cast, int mana)
{
    itmNAME = name;
    weapon = type; 
    strMOD = str;
    dexMOD = dex;
    hpMOD = chp;
    castMOD = cast;
    manaMOD = mana;
}
