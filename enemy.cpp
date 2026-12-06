#include "enemy.h"

enemy::enemy(string NAME, int HP, int ATK, int XPdrop, int Gdrop)
{
    name = NAME;
    hp = HP;
    atk = ATK;
    xpDrop = XPdrop;
    gDrop = Gdrop;
}

int enemy::attack()
{
    return atk;
}

void enemy::takeDamage(int dmg)
{
    hp = hp - dmg;
    cout << name << " has taken " << dmg << "damage" << endl;
}

void enemy::die()
{
    cout << "The " << name << " has died." << endl;
    
}
/*
enemy::createGoblin()
{
    enemy Goblin("Goblin", 10, 5, 1, 5);
    cout << "A " << name << " has spawned." << endl;
}

void enemy::enemyturn()
{
    cout<< "The "<< name<< " attacks."<< endl;

}

void enemy::combat(string Nme)
{
    if (Nme == "Goblin")
    {
        createGoblin();
    }
    

    while (hp > 0 && getHP() > 0)
    {
        cout << "It is your turn!" << endl;
        cout << "1: Swing \n2: Cast Spell \n3: Defend \n4: Flee" << endl;
        int c = 0;
        while (c < 1 || c > 5)
        cout << "=>";
        cin >> c;
        if (c == 1)
        {
            player.swing();
        }
        else if (c == 2)
        {
            player.swing();
        }
        else if (c == 3)
        {

        }
        else if (c == 4)
        {

        }

        // restart while loop
        else
        {
            cerr << "Invalid Choice Entered. Please enter again.\n=>";
        }
    
        

    }
}
*/
