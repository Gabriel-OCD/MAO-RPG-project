#include "enemy.h"

enemy::enemy(string NAME, int HP, int ATK, int XPdrop, int Gdrop)
{
 name = NAME;
 hp = HP;
 atk = ATK;
 xpDrop = XPdrop;
 gDrop = Gdrop;
}

void enemy::die()
{
    cout<< "The "<< name << " has died."<<endl;
    
}

void enemy::createGoblin()
{
    enemy Goblin("Goblin", 10, 5, 1, 5);
    cout<< "A " << name << " has spawned."<<endl;
}
