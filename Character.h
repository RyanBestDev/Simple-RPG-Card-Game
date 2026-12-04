#ifndef CHARACTER_H
#define CHARACTER_H

#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

class Character {
    public:
        Character(string name, int maxHp)
            : name_(name), hp_(maxHp), maxHp_(maxHp), block_(0) {}

        virtual ~Character() = default;

        virtual void takeTurn(Character& target) = 0;

        void startTurn() {
            block_ = 0;
        }

        void takeDamage(int amount) {
            int blocked = min(block_, amount);
            block_ -= blocked;
            int dmg = amount - blocked;
            hp_ = max(0, hp_ - dmg);
            cout << "  " << name_ << " takes " << dmg << " damage";
            if (blocked > 0) cout << " (" << blocked << " blocked)";
            cout << ". [HP: " << hp_ << "/" << maxHp_ << "]\n";
        }

        void addBlock(int amount) {
            block_ += amount;
            cout << "  " << name_ << " gains " << amount << " Block. [Block: " << block_ << "]\n";
        }

        void heal(int amount) {
            int before = hp_;
            hp_ = min(maxHp_, hp_ + amount);
            cout << "  " << name_ << " heals " << (hp_ - before) << " HP. [HP: " << hp_ << "/" << maxHp_ << "]\n";
        }

        bool isAlive() const { return hp_ > 0; }
        string getName() const { return name_; }

        void printStatus() const {
            cout << name_ << " | HP: " << hp_ << "/" << maxHp_ << " | Block: " << block_ << "\n";
        }

        int getMaxHealth() const { return maxHp_; }


    protected:
        string name_;
        int hp_;
        int maxHp_;
        int block_;
};

class Enemy : public Character {
    public:
        Enemy(string name, int maxHp) : Character(name, maxHp), turn_(0) {}

        void takeTurn(Character& target) override {
            cout << "\n--- " << name_ << "'s Turn ---\n";
            executeAI(target);
            ++turn_;
        }

        virtual void executeAI(Character& target) = 0;
    

    protected:
        int turn_;
};


class Goblin : public Enemy {
    public:
        Goblin() : Enemy("Goblin", 30) {}

    void executeAI(Character& target) override {
        if (hp_ <= maxHp_ / 2) {
            cout << "  " << name_ << " goes into a frenzy!\n";
            target.takeDamage(10);
        } else {
            cout << "  " << name_ << " slashes with a dagger!\n";
            target.takeDamage(6);
        }
    }
};

class Orc : public Enemy {
    public:
        Orc() : Enemy("Orc", 45) {}

        void executeAI(Character& target) override {
            if (turn_ % 2 == 0) {
                cout << "  " << name_ << " raises its shield!\n";
                addBlock(8);
            } else {
                cout << "  " << name_ << " swings a heavy club!\n";
                target.takeDamage(12);
            }
        }
};

#endif
