#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <random>

using namespace std;
class Carte {
protected:
    char numar;
    string simbol;
    int valoareBaza() const {
        if (numar == 'T') {
            return 10;
        }
        if (numar == 'J') {
            return 12;
        }
        if (numar == 'Q') {
            return 13;
        }
        if (numar == 'K') {
            return 14;
        }
        if (numar == 'A') {
            return 15;
        }
        return numar - '0';
    }

public:
    Carte(char n, string s) : numar(n), simbol(s) {}
    virtual ~Carte() {}
    char getNumar() const {
        return numar;
    }
    string getSemn() const {
        return simbol;
    }
    string eticheta() const {
        string afisNumar;
        if (numar == 'T') {
            afisNumar = "10";
        } else {
            afisNumar = string(1, numar);
        }
        return afisNumar + " [" + simbol + "]";
    }
    virtual int putere() const {
        return valoareBaza();
    }
};

class CarteNorm : public Carte {
public:
    CarteNorm(char n, string s) : Carte(n, s) {}
};

class As : public Carte {
public:
    As(char n, string s) : Carte(n, s) {}
    int putere() const override {
        return 16;
    }
};

class JocRazboi {
private:
    queue<Carte*> cartiJucator;
    queue<Carte*> cartiAdversar;
    stack<Carte*> masa;
    int max_runde;
    void golesteStivaInCoada(queue<Carte*>& coada) {
        vector<Carte*> castig;
        while (!masa.empty()) {
            castig.push_back(masa.top());
            masa.pop();
        }
        for (size_t i = 0; i < castig.size(); i++) {
            coada.push(castig[i]);
        }
    }
    void golesteCoada(queue<Carte*>& coada) {
        while (!coada.empty()) {
            delete coada.front();
            coada.pop();
        }
    }
    void golesteStiva(stack<Carte*>& stiva) {
        while (!stiva.empty()) {
            delete stiva.top();
            stiva.pop();
        }
    }
    void joacaRunda() {
        if (!cartiJucator.empty() && !cartiAdversar.empty()) {
            Carte* cJucator = cartiJucator.front();
            cartiJucator.pop();
            masa.push(cJucator);
            Carte* cAdvesar = cartiAdversar.front();
            cartiAdversar.pop();
            masa.push(cAdvesar);
            cout << endl << "Tu ai pus: " << cJucator->eticheta() << " | Botul a pus: " << cAdvesar->eticheta() << endl;
            if (cJucator->putere() > cAdvesar->putere()) {
                cout << "Castigi runda! Iei " << masa.size() << " carti." << endl;
                golesteStivaInCoada(cartiJucator);
            } else if (cAdvesar->putere() > cJucator->putere()) {
                cout << "Botul castiga runda! Ia " << masa.size() << " carti." << endl;
                golesteStivaInCoada(cartiAdversar);
            } else {
                int pasiRazboi;
                if (cJucator->getNumar() == 'A') {
                    pasiRazboi = 1;
                } else {
                    pasiRazboi = cJucator->putere();
                }
                cout << "RAZBOI!: fiecare pune " << pasiRazboi << " carti si se compara ultima carte!" << endl;
                Carte* ultimaJucator = nullptr;
                Carte* ultimaBot = nullptr;
                for (int i = 0; i < pasiRazboi; i++) {
                    if (!cartiJucator.empty()) {
                        ultimaJucator = cartiJucator.front();
                        cartiJucator.pop();
                        masa.push(ultimaJucator);
                    }
                    if (!cartiAdversar.empty()) {
                        ultimaBot = cartiAdversar.front();
                        cartiAdversar.pop();
                        masa.push(ultimaBot);
                    }
                }
                if (ultimaJucator == nullptr && ultimaBot == nullptr) {
                    cout << "Niciun jucator nu mai are carti." << endl;
                } else if (ultimaJucator == nullptr) {
                    cout << "Ai ramas fara carti. Botul ia teancul."<<endl;
                    golesteStivaInCoada(cartiAdversar);
                } else if (ultimaBot == nullptr) {
                    cout << "Botul a ramas fara carti. Tu iei teancul."<<endl;
                    golesteStivaInCoada(cartiJucator);
                } else {
                    cout << "Comparare finala din razboi -> Tu: " << ultimaJucator->eticheta() << " vs Bot: " << ultimaBot->eticheta() << endl;
                    if (ultimaJucator->putere() > ultimaBot->putere()) {
                        cout << "Ai castigat razboiul! Iei " << masa.size() << " carti." << endl;
                        golesteStivaInCoada(cartiJucator);
                    } else if (ultimaBot->putere() > ultimaJucator->putere()) {
                        cout << "Botul a castigat razboiul! Ia " << masa.size() << " carti." << endl;
                        golesteStivaInCoada(cartiAdversar);
                    } else {
                        cout << "Din nou egalitate la ultima carte! Razboiul continua" << endl;
                        joacaRunda();
                    }
                }
            }
        }
    }

public:
    JocRazboi(int maxRunde = 50) : max_runde(maxRunde) {
        vector<Carte*> pachet;
        string semne[4] = {"romb", "trefla", "inima neagra", "inima rosie"};
        char numere[13] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 13; j++) {
                if (numere[j] == 'A') {
                    pachet.push_back(new As(numere[j], semne[i]));
                } else {
                    pachet.push_back(new CarteNorm(numere[j], semne[i]));
                }
            }
        }
        random_device rd;
        mt19937 generator(rd());
        shuffle(pachet.begin(), pachet.end(), generator);
        for (size_t i = 0; i < pachet.size(); i++) {
            if (i % 2 == 0) {
                cartiJucator.push(pachet[i]);
            } else {
                cartiAdversar.push(pachet[i]);
            }
        }
    }
    ~JocRazboi() {
        golesteCoada(cartiJucator);
        golesteCoada(cartiAdversar);
        golesteStiva(masa);
    }
    void porneste() {
        int runda = 1;
        char comanda;
        while (!cartiJucator.empty() && !cartiAdversar.empty() && runda <= max_runde) {
            cout <<endl<< "Runda " << runda << endl<< "Cartile tale: " << cartiJucator.size() << " | Cartile botului: " << cartiAdversar.size() << endl;
            cout << "Apasa tastele + si Enter pentru a juca cartea: ";
            cin >> comanda;
            joacaRunda();
            runda++;
        }
        cout <<endl<<"REZULTAT FINAL"<<endl;
        if (cartiJucator.size() > cartiAdversar.size()) {
            cout << "Ai castigat jocul!" << endl;
        } else if (cartiAdversar.size() > cartiJucator.size()) {
            cout << "Botul a castigat jocul!" << endl;
        } else {
            cout << "Jocul s-a incheiat la egalitate!" << endl;
        }
    }
};
int main() {
    JocRazboi joc;
    joc.porneste();
    return 0;
}
