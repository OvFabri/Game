#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime> 
#include <limits> 

using namespace std;


void pause() {
    cout << "\n  [Press ENTER to continue...]";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printDivider() {
    cout << "\n  ══════════════════════════════════════════\n";
}

void printHeader(const string& title) {
    printDivider();
    cout << "   ⚔  " << title << "\n";
    printDivider();
}

int getChoice(int min, int max) {
    int choice;
    while (true) {
        cout << "\n  > Your choice: ";
        if (cin >> choice && choice >= min && choice <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  ✗  Invalid choice. Enter " << min << "–" << max << ".\n";
    }
}


struct Player {
    string name;
    int    hp       = 100;
    int    maxHp    = 100;
    int    attack   = 15;
    int    gold     = 0;
    bool   hasKey   = false;
    bool   hasTorch = false;
    int    potions  = 1;
};

void showStatus(const Player& p) {
    cout << "\n  ┌─ STATUS ──────────────────────────────┐\n";
    cout << "  │  " << p.name
         << "   HP: " << p.hp << "/" << p.maxHp
         << "   Gold: " << p.gold
         << "   Potions: " << p.potions << "\n";
    cout << "  │  Key: " << (p.hasKey ? "✓" : "✗")
         << "   Torch: " << (p.hasTorch ? "✓" : "✗") << "\n";
    cout << "  └───────────────────────────────────────┘\n";
}


struct Enemy {
    string name;
    int    hp;
    int    maxHp;
    int    attack;
    int    reward;  
};

bool doCombat(Player& player, Enemy enemy) {
    printHeader("COMBAT: " + enemy.name);
    cout << "  A " << enemy.name << " blocks your path!\n";
    cout << "  Enemy HP: " << enemy.hp
         << "  |  Your HP: " << player.hp << "\n";

    while (player.hp > 0 && enemy.hp > 0) {
        cout << "\n  ── Round ──────────────────────────────\n";
        cout << "  " << enemy.name << " HP: " << enemy.hp
             << "   |   " << player.name << " HP: " << player.hp << "\n\n";
        cout << "  1) Attack      2) Defend (+5 armor)    3) Use Potion\n";
        int action = getChoice(1, 3);

        int armor = 0;


        switch (action) {
            case 1: {
                int dmg = player.attack + rand() % 6;   // 15–20
                enemy.hp -= dmg;
                cout << "  ⚔  You deal " << dmg << " damage!\n";
                break;
            }
            case 2: {
                int dmg = player.attack / 2 + rand() % 4;
                enemy.hp -= dmg;
                armor = 5;
                cout << "  🛡  You defend and deal " << dmg << " damage!\n";
                break;
            }
            case 3: {
                if (player.potions > 0) {
                    int heal = 30 + rand() % 11;  // 30–40
                    player.hp = min(player.maxHp, player.hp + heal);
                    player.potions--;
                    cout << "  🧪  You gulp a potion and recover " << heal << " HP!\n";
                } else {
                    cout << "  ✗  No potions left! You waste your turn.\n";
                }
                break;
            }
        }

        if (enemy.hp <= 0) break;


        int eDmg = max(0, (enemy.attack + rand() % 6) - armor);
        player.hp -= eDmg;
        cout << "  💀  " << enemy.name << " attacks for " << eDmg << " damage!\n";
    }

    if (player.hp <= 0) {
        player.hp = 0;
        return false;
    }

    cout << "\n  ★  You defeated the " << enemy.name
         << " and found " << enemy.reward << " gold!\n";
    player.gold += enemy.reward;
    return true;
}


bool room_entrance(Player& player) {
    printHeader("THE IRON GATE");
    cout << "  You stand before the Forgotten Vault — a crumbling dungeon\n"
         << "  half-swallowed by ivy. A cold wind carries the smell of rust.\n\n"
         << "  A battered sign reads: 'None return. None are warned twice.'\n\n"
         << "  1) Slip through the rusted gate\n"
         << "  2) Search the gatehouse for supplies first\n";

    int c = getChoice(1, 2);
    if (c == 2) {
        cout << "\n  You rummage through the gatehouse and find a torch!\n"
             << "  (+1 Torch, +10 Gold)\n";
        player.hasTorch = true;
        player.gold    += 10;
        pause();
    }
    return true;
}

bool room_hallway(Player& player) {
    printHeader("THE LONG HALLWAY");
    cout << "  Flickering torches line cracked stone walls.\n"
         << "  Something skitters in the darkness ahead.\n\n";

    if (!player.hasTorch) {
        cout << "  Without a torch, you can barely see. A pressure plate\n"
             << "  catches your boot — CLICK — darts fly from the walls!\n"
             << "  (-20 HP)\n";
        player.hp -= 20;
        if (player.hp <= 0) {
            cout << "\n  ☠  The trap proves fatal. Your adventure ends here.\n";
            return false;
        }
        pause();
    } else {
        cout << "  Your torch reveals a pressure plate just in time!\n"
             << "  You step over it safely.\n";
        pause();
    }

    cout << "\n  Two passages branch ahead.\n\n"
         << "  1) Left corridor — sounds of dripping water\n"
         << "  2) Right corridor — faint growling\n";
    int c = getChoice(1, 2);

    if (c == 1) {
        cout << "\n  You find a small cache of supplies: a healing potion!\n";
        player.potions++;
        cout << "  (+1 Potion)\n";
        pause();
    } else {
        // Combat
        Enemy rat = {"Giant Rat", 30, 30, 8, 15};
        if (!doCombat(player, rat)) {
            cout << "\n  ☠  You collapse. The rats feast. Game over.\n";
            return false;
        }
        pause();
    }
    return true;
}

bool room_vault_door(Player& player) {
    printHeader("THE VAULT DOOR");
    cout << "  A massive iron door dominates the chamber.\n"
         << "  Three locks gleam in your torchlight.\n\n"
         << "  A ghostly inscription reads:\n"
         << "  'Gold opens the first. Wit opens the second.\n"
         << "   Only those who carry the Vault Key open the third.'\n\n";

    if (player.gold >= 30) {
        cout << "  You drop 30 gold coins into the slot — CLUNK.\n"
             << "  The first lock clicks open.  (-30 Gold)\n";
        player.gold -= 30;
    } else {
        cout << "  You lack the 30 gold for the first lock.\n"
             << "  The door won't budge. You retreat — adventure over.\n";
        return false;
    }

    cout << "\n  A stone sphinx hisses a riddle:\n"
         << "  'I have cities but no houses, mountains but no trees,\n"
         << "   water but no fish, and roads but no cars. What am I?'\n\n"
         << "  1) A dream\n"
         << "  2) A map\n"
         << "  3) A mirror\n";
    int ans = getChoice(1, 3);
    if (ans == 2) {
        cout << "\n  The sphinx nods. The second lock springs open!\n";
    } else {
        cout << "\n  'Wrong!' The sphinx blasts you with cold air.  (-15 HP)\n";
        player.hp -= 15;
        if (player.hp <= 0) {
            cout << "\n  ☠  The cold claims you. Game over.\n";
            return false;
        }
        cout << "  The second lock stays shut. You must find another way.\n"
             << "  Defeated, you retreat. Adventure over.\n";
        return false;
    }


    if (player.hasKey) {
        cout << "\n  You produce the Vault Key. It slides in perfectly.\n"
             << "  The third lock shatters — the door swings wide!\n";
    } else {
        cout << "\n  You search your pockets — no key. The door stands firm.\n"
             << "  You sigh and retreat. Adventure over.\n";
        return false;
    }

    pause();
    return true;
}

bool room_guardian(Player& player) {
    printHeader("THE GUARDIAN");
    cout << "  Inside the vault, a skeletal knight rises from a throne.\n"
         << "  Its hollow eyes glow crimson.\n\n"
         << "  'INTRUDER. Only one leaves this room.'\n\n"
         << "  1) Fight the Guardian\n"
         << "  2) Attempt to flee (50/50 chance)\n";

    int c = getChoice(1, 2);
    if (c == 2) {
        if (rand() % 2 == 0) {
            cout << "\n  You sprint back through the door and seal it shut!\n"
                 << "  You escape with your life — but without the treasure.\n"
                 << "\n  ENDING: The Coward's Escape 🏃\n";
            return false;   // signals "ending reached, not death"
        } else {
            cout << "\n  The Guardian catches you in two strides and hurls you back!\n"
                 << "  (-25 HP)  The fight is unavoidable.\n";
            player.hp -= 25;
            if (player.hp <= 0) {
                cout << "\n  ☠  You don't survive the throw. Game over.\n";
                return false;
            }
        }
    }

    Enemy guardian = {"Skeleton Guardian", 60, 60, 18, 50};
    if (!doCombat(player, guardian)) {
        cout << "\n  ☠  The Guardian defeats you. The vault claims another soul.\n";
        return false;
    }

    pause();
    return true;
}

void room_treasure(const Player& player) {
    printHeader("THE TREASURE CHAMBER");
    cout << "  The Guardian crumbles to ash.\n"
         << "  Before you glitters a mountain of gold, ancient scrolls,\n"
         << "  and a crown that seems to hum with power.\n\n"
         << "  You fill your pack with as much as you can carry and step\n"
         << "  into the dawn outside the Forgotten Vault — victorious.\n\n"
         << "  ★ ★ ★  YOU WIN!  ★ ★ ★\n\n"
         << "  ── Final Stats ────────────────────────────\n"
         << "   HP Remaining : " << player.hp << "/" << player.maxHp << "\n"
         << "   Gold Carried : " << player.gold << "\n"
         << "  ──────────────────────────────────────────\n\n"
         << "  ENDING: Hero of the Forgotten Vault 🏆\n";
}


bool room_secret(Player& player) {
    printHeader("THE HIDDEN ALCOVE");
    cout << "  Behind a loose stone you discover a tiny alcove.\n"
         << "  A skeleton sits propped against the wall clutching a key.\n\n"
         << "  1) Take the key\n"
         << "  2) Leave it — feels cursed\n";
    int c = getChoice(1, 2);
    if (c == 1) {
        cout << "\n  The key is warm to the touch. Something about it feels right.\n"
             << "  (+Vault Key)\n";
        player.hasKey = true;
    }
    pause();
    return true;
}


int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    cout << "\n\n";
    cout << "  ╔══════════════════════════════════════════╗\n";
    cout << "  ║   ECHOES OF THE FORGOTTEN VAULT          ║\n";
    cout << "  ║   A Terminal Adventure                   ║\n";
    cout << "  ╚══════════════════════════════════════════╝\n\n";
    cout << "  What is your name, adventurer? ";

    Player player;
    getline(cin, player.name);
    if (player.name.empty()) player.name = "Adventurer";

    cout << "\n  Welcome, " << player.name
         << ". Steel yourself — the Vault awaits.\n";
    pause();

    if (!room_entrance(player)) goto dead;
    showStatus(player);
    pause();

    if (!room_hallway(player)) goto dead;
    showStatus(player);

    {
        printDivider();
        cout << "  Before pressing on, you notice a draught from the east wall.\n\n"
             << "  1) Investigate the east wall\n"
             << "  2) Press straight on to the vault\n";
        int branch = getChoice(1, 2);
        if (branch == 1) {
            if (!room_secret(player)) goto dead;
        }
    }


    if (!room_vault_door(player)) {
        printDivider();
        cout << "  Your adventure ends outside the sealed vault.\n"
             << "  Perhaps another day...\n\n";
        return 0;
    }


    if (!room_guardian(player)) {
        printDivider();
        return 0;
    }

    room_treasure(player);
    printDivider();
    return 0;

dead:
    printDivider();
    cout << "  Your story ends here, " << player.name << ".\n"
         << "  The Forgotten Vault swallows another brave soul.\n\n"
         << "  GAME OVER\n";
    printDivider();
    return 0;
}