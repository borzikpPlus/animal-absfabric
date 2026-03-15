#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Herbivore {
public:
    string name;
    int weight;
    bool alive;

    Herbivore(string n, int w) : name(n), weight(w), alive(true) {}

    virtual void eatGrass() = 0;
    virtual ~Herbivore() {}
};

class Carnivore {
public:
    string name;
    int power;

    Carnivore(string n, int p) : name(n), power(p) {}

    virtual void eat(Herbivore* prey) = 0;
    virtual ~Carnivore() {}
};

class Wildebeest : public Herbivore {
public:
    Wildebeest(string n, int w) : Herbivore(n, w) {}

    void eatGrass() override {
        weight += 10;
        cout << "Антилопа Гну " << name << " поела травы. Вес: " << weight << endl;
    }
};

class Bison : public Herbivore {
public:
    Bison(string n, int w) : Herbivore(n, w) {}

    void eatGrass() override {
        weight += 10;
        cout << "Бизон " << name << " поел травы. Вес: " << weight << endl;
    }
};

class Lion : public Carnivore {
public:
    Lion(string n, int p) : Carnivore(n, p) {}

    void eat(Herbivore* prey) override {
        if (!prey->alive) {
            cout << "Лев " << name << " пытается съесть " << prey->name << ", но жертва уже мертва." << endl;
            return;
        }
        cout << "Лев " << name << " (сила: " << power << ") охотится на " << prey->name << " (вес: " << prey->weight << ")" << endl;
        if (power > prey->weight) {
            power += 10;
            prey->alive = false;
            cout << "  -> Лев победил! Сила: " << power << endl;
        }
        else {
            power -= 10;
            cout << "  -> Лев проиграл. Сила: " << power << endl;
        }
    }
};

class Wolf : public Carnivore {
public:
    Wolf(string n, int p) : Carnivore(n, p) {}

    void eat(Herbivore* prey) override {
        if (!prey->alive) {
            cout << "Волк " << name << " пытается съесть " << prey->name << ", но жертва уже мертва." << endl;
            return;
        }
        cout << "Волк " << name << " (сила: " << power << ") охотится на " << prey->name << " (вес: " << prey->weight << ")" << endl;
        if (power > prey->weight) {
            power += 10;
            prey->alive = false;
            cout << "  -> Волк победил! Сила: " << power << endl;
        }
        else {
            power -= 10;
            cout << "  -> Волк проиграл. Сила: " << power << endl;
        }
    }
};

class Continent {
public:
    string name;
    vector<Herbivore*> herbivores;
    vector<Carnivore*> carnivores;

    Continent(string n) : name(n) {}

    virtual void populate() = 0;

    virtual ~Continent() {
        for (Herbivore* h : herbivores) delete h;
        for (Carnivore* c : carnivores) delete c;
    }
};

class Africa : public Continent {
public:
    Africa() : Continent("Африка") {}

    void populate() override {
        herbivores.push_back(new Wildebeest("Симба", 50));
        herbivores.push_back(new Wildebeest("Нала", 45));
        carnivores.push_back(new Lion("Муфаса", 80));
        carnivores.push_back(new Lion("Шрам", 40));
    }
};

class NorthAmerica : public Continent {
public:
    NorthAmerica() : Continent("Северная Америка") {}

    void populate() override {
        herbivores.push_back(new Bison("Буффало", 70));
        herbivores.push_back(new Bison("Билл", 30));
        carnivores.push_back(new Wolf("Серый", 60));
        carnivores.push_back(new Wolf("Белый", 25));
    }
};

class AnimalWorld {
    vector<Continent*> continents;
public:
    AnimalWorld() {
        Continent* africa = new Africa();
        africa->populate();
        continents.push_back(africa);

        Continent* northAmerica = new NorthAmerica();
        northAmerica->populate();
        continents.push_back(northAmerica);
    }

    void mealsHerbivores() {
        cout << "\n=== Питание травоядных ===" << endl;
        for (Continent* c : continents) {
            cout << "[" << c->name << "]" << endl;
            for (Herbivore* h : c->herbivores) {
                h->eatGrass();
            }
        }
    }

    void nutritionCarnivores() {
        cout << "\n=== Охота плотоядных ===" << endl;
        for (Continent* c : continents) {
            cout << "[" << c->name << "]" << endl;
            int preyIndex = 0;
            for (Carnivore* predator : c->carnivores) {
                if (preyIndex < (int)c->herbivores.size()) {
                    predator->eat(c->herbivores[preyIndex]);
                    preyIndex++;
                }
            }
        }
    }

    ~AnimalWorld() {
        for (Continent* c : continents) delete c;
    }
};

int main() {
    AnimalWorld world;

    world.mealsHerbivores();
    world.nutritionCarnivores();

    return 0;
}