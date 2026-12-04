#include "Player.h"

int main() {
    cout << "=== Card RPG ===\n";
    cout << "Choose class: [1] Warrior (60 HP, 3 Energy)  [2] Mage (45 HP, 4 Energy)" << endl;

    int choice = 1;
    if (!(cin >> choice)) {
        choice = 1;
    }

    Player* player;

    if (choice == 2) {
        player = new Mage();
    } else {
        player = new Warrior();
    }


    while (true) {
        Enemy* enemy;

        int random = rand() % 2;
        if (random == 0) {
            enemy = new Goblin();
        } else {
            enemy = new Orc();
        }

        cout << "\nA wild " << enemy->getName() << " appears!\n";
        while (player->isAlive() && enemy->isAlive()) {
            player->startTurn();
            player->takeTurn(*enemy);

            if (!enemy->isAlive()) break;

            enemy->startTurn();
            enemy->takeTurn(*player);
        }

        if (!player->isAlive()) {
            cout << "\nYou have been defeated!\n";
            delete enemy;
            break;
        }

        cout << "\nYou defeated " << enemy->getName() << "!\n";

        delete enemy;
        
        cout << "\nChoose [0] to continue or [1] to quit the game.\n";
        cin >> choice;
        if (choice == 1) break;

        player->setMaxEnergy(player->getMaxEnergy());
        cout << "Brave Choice! A new enemy await you.\n";
        player->heal((int) (player->getMaxHealth() / 2));
    }

    cout << "\n=== GAME OVER ===\n";

    delete player;

    return 0;
}
