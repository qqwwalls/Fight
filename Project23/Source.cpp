#include <iostream>
#include <string>
using namespace std;

class Character {
protected:
    string name;
    int health;
    int damage;
public:
    Character(string n, int h, int d) : name(n), health(h), damage(d) {}
    virtual ~Character() {}

    virtual void attack() {
        cout << name << " attacks!" << endl;
    }
    virtual void defend() {
        cout << name << " defends!" << endl;
    }

    int getDamage() const { return damage; }
    void takeDamage(int d) { health -= d; if (health < 0) health = 0; }
    int getHealth() const { return health; }
    const string& getName() const { return name; }
};

class Warrior : public Character {
public:
    Warrior(string n, int h, int d) : Character(n, h, d) {}
    void attack() override { cout << name << " swings a sword!" << endl; }
    void defend() override { cout << name << " raises a shield!" << endl; }
};

class Archer : public Character {
public:
    Archer(string n, int h, int d) : Character(n, h, d) {}
    void attack() override { cout << name << " shoots an arrow!" << endl; }
    void defend() override { cout << name << " dodges backwards!" << endl; }
};

class Mage : public Character {
public:
    Mage(string n, int h, int d) : Character(n, h, d) {}
    void attack() override { cout << name << " casts a spell!" << endl; }
    void defend() override { cout << name << " conjures a barrier!" << endl; }
};

class BattleArena {
public:
    void fight(Character* c1, Character* c2) {
        cout << "= Fight: " << c1->getName() << " vs " << c2->getName() << " =" << endl;

        c1->attack();
        c2->takeDamage(c1->getDamage());
        c2->defend();

        c2->attack();
        c1->takeDamage(c2->getDamage());
        c1->defend();

        cout << "--- After exchange ---" << endl;
        cout << c1->getName() << " HP: " << c1->getHealth() << endl;
        cout << c2->getName() << " HP: " << c2->getHealth() << endl;
        cout << "========================" << endl << endl;
    }
};

int main() {
    BattleArena arena;

    Character* p1 = new Warrior("Deimon", 100, 25);
    Character* p2 = new Archer("Stefan", 80, 15);
    Character* p3 = new Mage("Elena", 70, 30);

    arena.fight(p1, p2);
    arena.fight(p2, p3);
    arena.fight(p3, p1);

    delete p1;
    delete p2;
    delete p3;
    return 0;
}
