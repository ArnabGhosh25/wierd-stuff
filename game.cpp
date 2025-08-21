#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <algorithm>

using namespace std;

// -----------------------------
// Utility Functions
// -----------------------------
void typeWriter(const string &text, int delay=20) {
    for(char c : text) {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(delay));
    }
    cout << endl;
}

int randomInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// -----------------------------
// Color Codes
// -----------------------------
string RED = "\033[1;31m";
string GREEN = "\033[1;32m";
string BLUE = "\033[1;34m";
string YELLOW = "\033[1;33m";
string CYAN = "\033[1;36m";
string MAGENTA = "\033[1;35m";
string RESET = "\033[0m";

// -----------------------------
// Base Wrestler Class
// -----------------------------
class Wrestler {
protected:
    string name;
    string style;
    string emoji;
    int hp;
    int stamina;
    int specialBar;
    bool defendingNext;
    vector<string> basicMoves;

public:
    Wrestler(string n, string s, string e, vector<string> bm)
        : name(n), style(s), emoji(e), hp(100), stamina(50), specialBar(0),
          defendingNext(false), basicMoves(bm) {}

    virtual ~Wrestler() {}

    string getName() { return name; }
    string getEmoji() { return emoji; }
    int getHP() { return hp; }
    int getStamina() { return stamina; }
    int getSpecial() { return specialBar; }

    void takeDamage(int dmg) {
        if(defendingNext) {
            dmg = dmg * 20 / 100;
            defendingNext = false;
            typeWriter(GREEN + name + " blocks with a shield! 🛡️ Damage reduced!" + RESET);
        }
        hp -= dmg;
        if(hp < 0) hp = 0;
    }

    void restoreHP(int amt) {
        hp += amt;
        if(hp > 100) hp = 100;
    }

    void restoreStamina(int amt) {
        stamina += amt;
        if(stamina > 50) stamina = 50;
    }

    void increaseSpecial(int amt) {
        specialBar += amt;
        if(specialBar > 100) specialBar = 100;
    }

    void defend() { defendingNext = true; typeWriter(CYAN + name + " is defending! 🛡️" + RESET); }

    virtual void basicMove(Wrestler &opponent) {
        string move = basicMoves[randomInt(0,basicMoves.size()-1)];
        int damage = 10;
        typeWriter(YELLOW + name + " uses " + move + " ⚡ on " + opponent.getName() + "!" + RESET);
        opponent.takeDamage(damage);
        increaseSpecial(10);
        stamina -= 5;
        if(stamina < 0) stamina = 0;
    }

    virtual void specialMove(Wrestler &opponent) = 0;
    virtual void finisher(Wrestler &opponent) = 0;

    void heal() {
        if(stamina < 10) {
            typeWriter(name + " tries to heal but lacks stamina! 🍀❌");
            return;
        }
        restoreHP(20);
        stamina -= 10;
        typeWriter(GREEN + name + " heals +20 HP! 🍀" + RESET);
    }

    void regenerateStamina() {
        restoreStamina(15);
        typeWriter(CYAN + name + " regenerates +15 Stamina! ⚡" + RESET);
    }

    bool pin(Wrestler &opponent) {
        if(opponent.getHP() <= 5) {
            bool success = randomInt(0,1);
            if(success) {
                typeWriter(RED + name + " pins " + opponent.getName() + " SUCCESS! 🎯💥" + RESET);
                return true;
            } else {
                typeWriter(name + " attempts a pin but fails! ❌");
            }
        } else {
            typeWriter(name + " tries to pin but HP > 5, impossible! ❌");
        }
        return false;
    }

    bool submission(Wrestler &opponent) {
        if(opponent.getStamina() <= 5) {
            bool success = randomInt(0,1);
            if(success) {
                typeWriter(RED + name + " makes " + opponent.getName() + " submit SUCCESS! 🔥" + RESET);
                return true;
            } else {
                typeWriter(name + " attempts submission but fails! ❌");
            }
        } else {
            typeWriter(name + " tries submission but stamina > 5, impossible! ❌");
        }
        return false;
    }

    void showStatus() {
        cout << MAGENTA << name << " " << emoji << RESET << endl;
        int hpBlocks = hp / 10;
        cout << "HP     [";
        for(int i=0;i<hpBlocks;i++) cout << "🟥";
        for(int i=hpBlocks;i<10;i++) cout << " ";
        cout << "] " << hp << "/100 ❤️" << endl;

        int stBlocks = stamina / 5;
        cout << "Stamina[";
        for(int i=0;i<stBlocks;i++) cout << "🟩";
        for(int i=stBlocks;i<10;i++) cout << " ";
        cout << "] " << stamina << "/50 ⚡" << endl;

        int spBlocks = specialBar / 10;
        cout << "Special[";
        for(int i=0;i<spBlocks;i++) cout << "🟦";
        for(int i=spBlocks;i<10;i++) cout << " ";
        cout << "] " << specialBar << "/100 🔵" << endl;
        cout << endl;
    }

    bool isAlive() { return true; } // match continues until pin/submission
};

// -----------------------------
// Derived Classes
// -----------------------------
class Powerhouse : public Wrestler {
protected:
    vector<string> specialMoves;
public:
    Powerhouse(string n,string e, vector<string> bm)
        : Wrestler(n,"Powerhouse",e,bm) {
        specialMoves = {"Power Slam 💥","Groundbreaker ⚡","Mega Punch 🏋️"};
    }
    void specialMove(Wrestler &opponent) override {
        if(stamina<10){ typeWriter(name + " tried a special but lacks stamina! ❌"); return; }
        string move = specialMoves[randomInt(0,2)];
        typeWriter(BLUE + name + " performs special move " + move + " 💫 on " + opponent.getName() + RESET);
        opponent.takeDamage(20);
        stamina -= 10;
        increaseSpecial(20);
    }
};

class HighFlyer : public Wrestler {
protected:
    vector<string> specialMoves;
public:
    HighFlyer(string n,string e, vector<string> bm)
        : Wrestler(n,"HighFlyer",e,bm) {
        specialMoves = {"Flying Clothesline 🕊️","Superkick ⚡","Springboard Smash 🏹"};
    }
    void specialMove(Wrestler &opponent) override {
        if(stamina<10){ typeWriter(name + " tried a special but lacks stamina! ❌"); return; }
        string move = specialMoves[randomInt(0,2)];
        typeWriter(BLUE + name + " performs special move " + move + " 💫 on " + opponent.getName() + RESET);
        opponent.takeDamage(18);
        stamina -= 10;
        increaseSpecial(20);
    }
};

class Brawler : public Wrestler {
protected:
    vector<string> specialMoves;
public:
    Brawler(string n,string e, vector<string> bm)
        : Wrestler(n,"Brawler",e,bm) {
        specialMoves = {"Clothesline 💪","Stunner 🥶","Battering Ram 🪨"};
    }
    void specialMove(Wrestler &opponent) override {
        if(stamina<10){ typeWriter(name + " tried a special but lacks stamina! ❌"); return; }
        string move = specialMoves[randomInt(0,2)];
        typeWriter(BLUE + name + " performs special move " + move + " 💫 on " + opponent.getName() + RESET);
        opponent.takeDamage(15);
        stamina -= 10;
        increaseSpecial(20);
    }
};

// -----------------------------
// Grandchild Wrestlers
// -----------------------------
class JohnCena : public Powerhouse {
public:
    JohnCena() : Powerhouse("John Cena","🧢",{"Shoulder Slam 💪","Clothesline 💥","Leg Drop ⚡"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is charging Attitude Adjustment! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs Attitude Adjustment 🎯💥 on " + opponent.getName() + RESET);
        opponent.takeDamage(50); specialBar=0;
    }
};

class HulkHogan : public Powerhouse {
public:
    HulkHogan() : Powerhouse("Hulk Hogan","💪",{"Big Boot 🦵","Clap Slam 👏","Atomic Leg Drop ⚡"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is powering up! ⚡ Finisher not ready! ❌"); return; }
        typeWriter(RED + name + " performs Leg Drop 💥 on " + opponent.getName() + RESET);
        opponent.takeDamage(45); specialBar=0;
    }
};

class TheUndertaker : public Powerhouse {
public:
    TheUndertaker() : Powerhouse("The Undertaker","⚰️",{"Chokeslam 💀","Old School 🪦","Leg Drop 💥"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is summoning Tombstone! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs Tombstone Piledriver 🎯💀 on " + opponent.getName() + RESET);
        opponent.takeDamage(50); specialBar=0;
    }
};

class ReyMysterio : public HighFlyer {
public:
    ReyMysterio() : HighFlyer("Rey Mysterio","🦅",{"619 Spin 🌀","Hurricanrana 💨","Springboard Kick 🏹"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is prepping 619! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs 619 🎯🦅 on " + opponent.getName() + RESET);
        opponent.takeDamage(45); specialBar=0;
    }
};

class ShawnMichaels : public HighFlyer {
public:
    ShawnMichaels() : HighFlyer("Shawn Michaels","💃",{"Sweet Chin Music 👟","Flying Elbow 💥","Dive Kick 🦵"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is charging Sweet Chin Music! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs Sweet Chin Music 🎯💥 on " + opponent.getName() + RESET);
        opponent.takeDamage(48); specialBar=0;
    }
};

class ShaneMcMahon : public HighFlyer {
public:
    ShaneMcMahon() : HighFlyer("Shane McMahon","🪂",{"Coast-to-Coast 🛩️","Leap Kick 💨","Flying Clothesline 🕊️"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is climbing the ropes! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs Coast-to-Coast 🎯🪂 on " + opponent.getName() + RESET);
        opponent.takeDamage(46); specialBar=0;
    }
};

class TheRock : public Brawler {
public:
    TheRock() : Brawler("The Rock","🪨",{"Rock Bottom 💥","People's Elbow ⚡","Punch 👊"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is electrifying the crowd! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs Rock Bottom 🎯🪨 on " + opponent.getName() + RESET);
        opponent.takeDamage(50); specialBar=0;
    }
};

class TripleH : public Brawler {
public:
    TripleH() : Brawler("Triple H","👑",{"Pedigree 💥","Sledgehammer Strike 🔨","Clothesline 💪"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is prepping Pedigree! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs Pedigree 🎯👑 on " + opponent.getName() + RESET);
        opponent.takeDamage(48); specialBar=0;
    }
};

class StoneCold : public Brawler {
public:
    StoneCold() : Brawler("Stone Cold","🥶",{"Stone Cold Stunner 💥","Brawling Punch 👊","Clothesline 💪"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is aiming for Stunner! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs Stone Cold Stunner 🎯🥶 on " + opponent.getName() + RESET);
        opponent.takeDamage(50); specialBar=0;
    }
};

class RandyOrton : public Brawler {
public:
    RandyOrton() : Brawler("Randy Orton","🐍",{"RKO 💥","Snap Kick ⚡","Clothesline 💪"}) {}
    void finisher(Wrestler &opponent) override {
        if(specialBar<100) { typeWriter(name + " is stalking RKO! ⚡ Finish not ready! ❌"); return; }
        typeWriter(RED + name + " performs RKO 🎯🐍 on " + opponent.getName() + RESET);
        opponent.takeDamage(50); specialBar=0;
    }
};

// -----------------------------
// Wrestler Pool
// -----------------------------
vector<Wrestler*> wrestlerPool = {
    new JohnCena(), new HulkHogan(), new TheUndertaker(),
    new ReyMysterio(), new ShawnMichaels(), new ShaneMcMahon(),
    new TheRock(), new TripleH(), new StoneCold(), new RandyOrton()
};

// -----------------------------
// AI Turn
// -----------------------------
void aiTurn(Wrestler* ai, Wrestler* player) {
    int choice = randomInt(1,100);
    if(ai->getSpecial()>=100) ai->finisher(*player);
    else if(choice<=40) ai->basicMove(*player);
    else if(choice<=70) ai->specialMove(*player);
    else if(choice<=80) ai->heal();
    else if(choice<=90) ai->defend();
    else ai->regenerateStamina();
}

// -----------------------------
// Ring Rendering
// -----------------------------
void renderRing(Wrestler* p1, Wrestler* p2, int turn) {
    vector<string> fightEmojis1 = {"( っ'-')╮=͟💣", "(っ'-')╮=͟💥", "(ง •̀_•́)ง"};
    vector<string> fightEmojis2 = {"(ง'̀-'́)ง ╾━╤デ", "ಇ(˵ಥ_ಥ˵)ಇ┻━┻", "(•_•)╯"};

    string fe1 = fightEmojis1[turn % fightEmojis1.size()];
    string fe2 = fightEmojis2[turn % fightEmojis2.size()];

    cout << MAGENTA << "╔═══════════════════════════════════════════════════════════════════════╗" << RESET << endl;

    // Top spacing
    for(int i=0;i<9;i++) cout << "║" << string(71,' ') << "║" << endl;

    // Middle line with names, emojis, fight emojis
    string middleLine = p1->getName() + " " + p1->getEmoji() + "   " + fe1 + "   " +
                        p2->getName() + " " + p2->getEmoji();

    int padding = 71 - middleLine.size();
    if(padding < 0) padding = 0; // Prevent length_error
    int padLeft = padding / 2;
    int padRight = padding - padLeft;

    cout << "║" << string(padLeft,' ') << middleLine << string(padRight,' ') << "           ║" << endl;

    // Bottom spacing
    for(int i=0;i<9;i++) cout << "║" << string(71,' ') << "║" << endl;

    // 3D floor
    cout << "║" << string(71,'=') << "║" << endl;

    cout << "╚═══════════════════════════════════════════════════════════════════════╝" << RESET << endl;
}




// -----------------------------
// Menu
// -----------------------------
void showMenu(vector<Wrestler*>& pool){
    typeWriter("Choose your wrestler:");
    for(int i=0;i<pool.size();i++){
        cout << i+1 << ". " << pool[i]->getName() << " " << pool[i]->getEmoji() << endl;
    }
}

// -----------------------------
// Game Loop
// -----------------------------
void gameLoop(Wrestler* p1, Wrestler* p2, bool vsAI) {
    int turn = 0;
    bool matchOver = false;
    while(!matchOver) {
        renderRing(p1,p2,turn);
        p1->showStatus();
        p2->showStatus();

        if(turn%2==0){ // Player1
            typeWriter("Player 1 turn! Choose action:");
            cout << "1. Basic Move\n2. Special Move\n3. Finisher\n4. Heal\n5. Defend\n6. Regenerate Stamina\n7. Pin\n8. Submission\n";
            int choice; cin >> choice;
            switch(choice){
                case 1: p1->basicMove(*p2); break;
                case 2: p1->specialMove(*p2); break;
                case 3: p1->finisher(*p2); break;
                case 4: p1->heal(); break;
                case 5: p1->defend(); break;
                case 6: p1->regenerateStamina(); break;
                case 7: if(p1->pin(*p2)) matchOver=true; break;
                case 8: if(p1->submission(*p2)) matchOver=true; break;
                default: typeWriter("Invalid choice! Skipping turn..."); break;
            }
        } else { // Player2 / AI
            if(vsAI) aiTurn(p2,p1);
            else {
                typeWriter("Player 2 turn! Choose action:");
                cout << "1. Basic Move\n2. Special Move\n3. Finisher\n4. Heal\n5. Defend\n6. Regenerate Stamina\n7. Pin\n8. Submission\n";
                int choice; cin >> choice;
                switch(choice){
                    case 1: p2->basicMove(*p1); break;
                    case 2: p2->specialMove(*p1); break;
                    case 3: p2->finisher(*p1); break;
                    case 4: p2->heal(); break;
                    case 5: p2->defend(); break;
                    case 6: p2->regenerateStamina(); break;
                    case 7: if(p2->pin(*p1)) matchOver=true; break;
                    case 8: if(p2->submission(*p1)) matchOver=true; break;
                    default: typeWriter("Invalid choice! Skipping turn..."); break;
                }
            }
        }
        turn++;
    }

    if(turn%2==1) typeWriter("🎉🏆 Player 1 (" + p1->getName() + ") WINS! 🏆🎉");
    else typeWriter("🎉🏆 Player 2 (" + p2->getName() + ") WINS! 🏆🎉");
}

// -----------------------------
// Main
// -----------------------------
int main() {
    srand(time(0));
    typeWriter(GREEN + "Welcome to WWE Turn-Based Wrestling Game! 🎉" + RESET);
    typeWriter("Select Game Mode:\n1. Single Player\n2. Multiplayer");
    int mode; cin >> mode;

    showMenu(wrestlerPool);
    int p1Choice, p2Choice;
    cout << "Player 1 select: "; cin >> p1Choice;
    Wrestler* player1 = wrestlerPool[p1Choice-1];

    if(mode==1){
        p2Choice = randomInt(1,wrestlerPool.size());
        while(p2Choice==p1Choice) p2Choice=randomInt(1,wrestlerPool.size());
    } else {
        cout << "Player 2 select: "; cin >> p2Choice;
        while(p2Choice==p1Choice){ cout << "Cannot pick same wrestler! Pick again: "; cin >> p2Choice; }
    }
    Wrestler* player2 = wrestlerPool[p2Choice-1];

    bool vsAI = (mode==1);
    gameLoop(player1,player2,vsAI);
}
