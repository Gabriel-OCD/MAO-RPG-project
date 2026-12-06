//RPG.h
//Team MAO
//28/10/2026
#include <string>
#include <fstream>
using namespace std;

class RPG
{
    public:
        void SaveGame();
        bool LoadGame();

    private:
    string name, Class;
    string Location;

    int level=1, statPoints=5, Cstr=0, Cdex=0, Ccon=0, Ccast=0, Cmana=0;
    int str_mod = 0, dex_mod = 0, hp_mod = 0, cast_mod = 0, mana_mod = 0;
    int XP=0, Gold=0, HP=1;
    bool endGame=1;
    public:
    
    friend class enemy;

    RPG();//default constructor
    // setter functions
    void setName(string newName){name = newName;}                           // set new character name
    void ClassSelect();

    void swing();
    void cast(int spell);

    void setLocation(string placeFC){Location = placeFC;}
    void setClass(string classFC){Class = classFC;}
    void setLevel(int levelFC){level = levelFC;}
    void setHP(int HPFC){HP = HPFC;}
    void setXP(int XPFC){XP = XPFC;}
    void setGold(int GoldFC){Gold = GoldFC;}


    void upgrade(); //function to upgrade stats
    void upStat(int statIncrease){statPoints = statPoints + statIncrease;}  // increase number of stat points 
    void upStr(int strUp){Cstr = Cstr + strUp;}                             //
    void upDex(int dexUp){Cdex = Cdex + dexUp;}                             //
    void upCon(int conUp){Ccon = Ccon + conUp;}                             //
    void upCast(int castUp){Ccast = Ccast + castUp;}                        //
    void upMana(int manaUp){Cmana = Cmana + manaUp;}                        //

    // getter functions
    string getName(){return name;}
    string getClass(){return Class;}
    bool getEndGame(){return endGame;}
    int getLevel(){return level;}
    int getPoints(){return statPoints;}
    int getStr(){return Cstr;}
    int getDex(){return Cdex;}
    int getCon(){return Ccon;}
    int getCast(){return Ccast;}
    int getMana(){return Cmana;}
    int getXP(){return XP;}
    int getGold(){return Gold;}
    string getLocation(){return Location;}
    int getHP() const {return HP;}

    //Combaat things
    void getHurt(int oof);

    // save functions
    void getLine();

    // menu functions
    void Menu();
    void displayStats();
    void Quit();
    
    // travelfunctions
    void travelMenu();
    void travelV(){}
    void travelF();
    void travelB(){}
    void travelD(){}

    void equip();


};

/*
while loop for copy & paste
        int c = 0;
        while (c < 1 || c > 5)
        cout << "=>";
        cin >> c;
        if (c == 1)
        {
            
        }
        else if (c == 2)
        {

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


*/
