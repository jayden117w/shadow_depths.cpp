#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// ---------- PLAYER ----------
struct Player {
    int hp = 100;
    int attack = 15;
    int defense = 5;
    int potions = 1;
    int gold = 0;
    int floor = 1;
};

// ---------- PROTOTYPES ----------
int randInt(int low, int high);
int getChoice(int low, int high);
void showStatus(const Player &p);
void fight(Player &p, bool isBoss);
void shop(Player &p);
void trap(Player &p);
void exploreFloor(Player &p);

// ---------- MAIN ----------
int main() {
    srand(time(0)); //using srand to generate random numbers for damage increments
    Player p;

    cout << "=== SHADOW DEPTHS === " << endl; //title of game
    cout << "You enter the dungeon with 1 potion. Survive 3 floors and the boss." << endl; //players starting stats/equipment

    while (p.floor <= 3 && p.hp > 0) {
        exploreFloor(p);
    }

    if (p.hp > 0) {
        fight(p, true);
    }

    if (p.hp > 0) {
        cout << "\n=== YOU WIN ===\n";
        showStatus(p);
    } else {
        cout << "\n=== YOU DIED ===\n";
        cout << "You made it to floor " << p.floor << " with " << p.gold << " gold.\n";
    }
    return 0;
}

// ---------- HELPERS ----------
int randInt(int low, int high) {
    return low + rand() % (high - low + 1);
}

// keeps asking until the player types a number between low and high
int getChoice(int low, int high) {
    int choice;
    cin >> choice;
    while (cin.fail() || choice < low || choice > high) {
        cin.clear();               // reset the error state
        cin.ignore(1000, '\n');    // throw away the bad input
        cout << "Enter a number from " << low << " to " << high << ": ";
        cin >> choice;
    }
    return choice;
}

void showStatus(const Player &p) {
    cout << "\nHP: " << p.hp << " | ATK: " << p.attack << " | DEF: " << p.defense
         << " | Potions: " << p.potions << " | Gold: " << p.gold << "\n";
}

// ---------- COMBAT ----------
void fight(Player &p, bool isBoss) {
    int enemyHp, enemyAtk, enemyDef;

    if (isBoss) {
        enemyHp = 80;
        enemyAtk = 20;
        enemyDef = 6;
        cout << "\nTHE WARDEN OF THE ABYSS rises from the dark!\n";
    } else {
        // enemies get tougher on each floor
        enemyHp = randInt(20, 30) + 10 * (p.floor - 1);
        enemyAtk = randInt(6, 10) + 3 * (p.floor - 1);
        enemyDef = p.floor;
        cout << "\nA monster lurches out of the dark!\n";
    }

    while (enemyHp > 0 && p.hp > 0) {
        cout << "\nYour HP: " << p.hp << " | Enemy HP: " << enemyHp << "\n";
        cout << "[1] Attack  [2] Use potion  [3] Flee\n> ";
        int choice = getChoice(1, 3);
        bool tookTurn = true;

        if (choice == 1) {
            int dmg = p.attack - enemyDef + randInt(-3, 3);
            if (dmg < 1) dmg = 1;
            enemyHp -= dmg;
            cout << "You hit for " << dmg << " damage.\n";
        } else if (choice == 2) {
            if (p.potions > 0) {
                p.potions--;
                p.hp += 30;
                if (p.hp > 100) p.hp = 100;
                cout << "You drink a potion. HP: " << p.hp << "\n";
            } else {
                cout << "No potions left!\n";
                tookTurn = false;
            }
        } else {
            if (isBoss) {
                cout << "You can't flee from the Warden!\n";
            } else if (randInt(1, 3) == 1) {
                cout << "You escaped!\n";
                return;
            } else {
                cout << "You couldn't get away!\n";
            }
        }

        //enemy strikes back if it is still alive
        if (tookTurn && enemyHp > 0) {
            int hit = enemyAtk - p.defense + randInt(-2, 2);
            if (hit < 1) hit = 1;
            p.hp -= hit;
            cout << "The enemy hits you for " << hit << " damage.\n";
        }
    }

    if (p.hp > 0) {
        int gold = randInt(5, 15) * p.floor;
        p.gold += gold;
        cout << "\nVictory! You find " << gold << " gold.\n";
        if (randInt(1, 3) == 1) {
            p.potions++;
            cout << "You also find a potion!\n";
        }
    }
}

// ---------- EVENTS ----------
void shop(Player &p) {
    cout << "\nA hooded merchant offers you items. Gold: " << p.gold << "\n";
    cout << "[1] Potion - 20 gold\n[2] Sharp blade (+5 ATK) - 35 gold\n[3] Leave\n> ";
    int choice = getChoice(1, 3);

    if (choice == 1 && p.gold >= 20) {
        p.gold -= 20;
        p.potions++;
        cout << "You buy a potion.\n";
    } else if (choice == 2 && p.gold >= 35) {
        p.gold -= 35;
        p.attack += 5;
        cout << "You buy the blade.\n";
    } else if (choice == 3) {
        cout << "You walk away.\n";
    } else {
        cout << "Not enough gold.\n";
    }
}

void trap(Player &p) {
    cout << "\nThe floor shifts under your feet...\n";
    if (randInt(1, 2) == 1) {
        int dmg = randInt(10, 20);
        p.hp -= dmg;
        cout << "Spikes! You take " << dmg << " damage.\n";
    } else {
        cout << "You jump back just in time.\n";
    }
}

// ---------- FLOOR ----------
void exploreFloor(Player &p) {
    cout << "\n--- FLOOR B" << p.floor << " ---\n";

    for (int room = 1; room <= 3 && p.hp > 0; room++) {
        cout << "\nRoom " << room << " of 3. You push open a heavy door... " << endl;
        int roll = randInt(1, 10);

        if (roll <= 6) {
            fight(p, false);
        } else if (roll <= 8) {
            shop(p);
        } else if (roll == 9) {
            trap(p);
        } else {
            cout << "The room is empty. Only silence. " << endl;
        }

        if (p.hp > 0) showStatus(p);
    }

    if (p.hp > 0) {
        p.floor++;
        cout << "\nYou find stairs leading deeper. " << endl;
    }
}
