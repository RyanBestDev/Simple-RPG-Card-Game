#ifndef CARD_H
#define CARD_H

#include "Character.h"

class Card {
    protected:
        string name_;
        int cost_;

    public:
        Card(string name, int cost) : name_(name), cost_(cost) {}


        virtual ~Card() = default;

        virtual void play(Character& user, Character& target) = 0;
        virtual void print() const = 0;

        
        int getCost() const { return cost_; }
        string getName() const { return name_; }
};


class AttackCard : public Card {
    public:
        AttackCard(string name, int cost, int damage)
            : Card(name, cost), damage_(damage) {}


        void play(Character& user, Character& target) override {
            cout << "  " << user.getName() << " plays " << name_ << "!\n";
            target.takeDamage(damage_);
        }

        void print() const override {
            cout << name_ << " (" << cost_ << " Energy) - Deal " << damage_ << " damage\n";
        }

        
    private: 
        int damage_;
};


class DefenseCard : public Card {
    public:
        DefenseCard(string name, int cost, int block)
            : Card(name, cost), block_(block) {}


        void play(Character& user, Character&) override {
            cout << "  " << user.getName() << " plays " << name_ << "!\n";
            user.addBlock(block_);
        }

        void print() const override {
            cout << name_ << " (" << cost_ << " Energy) - Gain " << block_ << " Block\n";
        }


    private: 
        int block_;
};

class HealCard : public Card {
    public:
        HealCard(string name, int cost, int amount)
            : Card(name, cost), amount_(amount) {}

        void play(Character& user, Character&) override {
            cout << "  " << user.getName() << " plays " << name_ << "!\n";
            user.heal(amount_);
        }

        void print() const override {
            cout << name_ << " (" << cost_ << " Energy) - Heal " << amount_ << " HP\n";
        }
    

    private:
        int amount_;
};

#endif
