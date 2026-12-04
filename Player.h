#ifndef PLAYER_H
#define PLAYER_H

#include "Card.h"
#include <limits>
#include <vector>
#include <random>

class Player : public Character {
    public:
        Player(string name, int maxHp, int maxEnergy)
            : Character(name, maxHp), energy_(maxEnergy), maxEnergy_(maxEnergy) {}

        ~Player() override {
            for (Card* c : hand_) {
                delete c;
            }
        }

        void takeTurn(Character& target) override {
            int random = rand() % 4;

            if (random < 3) {
                energy_++;
            }

            if (energy_ > maxEnergy_) {
                energy_ = maxEnergy_;
            }

            while (isAlive() && target.isAlive()) {
                cout << "\n-----------------------------\n";
                printStatus();
                cout << "Energy: " << energy_ << "/" << maxEnergy_ << "\n";
                target.printStatus();
                cout << "\nHand:\n";
                for (size_t i = 0; i < hand_.size(); ++i) {
                    cout << "  [" << (i + 1) << "] ";
                    hand_[i]->print();
                }
                cout << "  [0] End Turn\n> ";

                int choice = 0;
                if (!(cin >> choice)) {
                    if (cin.eof()) break;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "  Invalid input.\n";
                    continue;
                }

                if (choice == 0) {
                    break;
                } else if (choice >= 1 && choice <= static_cast<int>(hand_.size())) {
                    Card* chosen = hand_[choice - 1];
                    if (chosen->getCost() > energy_) {
                        cout << "  Not enough energy!\n";
                    } else {
                        energy_ -= chosen->getCost();
                        chosen->play(*this, target);
                    }
                    break;
                } else {
                    cout << "  Invalid choice.\n";
                }
            }
        }

        int getMaxEnergy() const { return maxEnergy_; }
        void setMaxEnergy(int maxEnergy) { maxEnergy_ = maxEnergy; }



    protected:
        int energy_;
        int maxEnergy_;
        vector<Card*> hand_;
};

class Warrior : public Player {
    public:
        Warrior() : Player("Warrior", 60, 3) {
            hand_.push_back(new AttackCard("Strike", 1, 6));
            hand_.push_back(new AttackCard("Heavy Hit", 2, 13));
            hand_.push_back(new DefenseCard("Shield", 1, 6));
        }
};

class Mage : public Player {
    public:
        Mage() : Player("Mage", 45, 4) {
            hand_.push_back(new AttackCard("Bolt", 1, 7));
            hand_.push_back(new AttackCard("Fireball", 2, 14));
            hand_.push_back(new HealCard("Heal", 1, 8));
        }
};

#endif
