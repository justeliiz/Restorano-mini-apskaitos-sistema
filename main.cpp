#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

bool getData(vector<menuItemType>& menuList) {
    ifstream failas("menu.txt");

    if (!failas.is_open()) {
        cout << "Klaida: nepavyko atidaryti menu.txt.\n";
        return false;
    }

    string eilute;
    int eilutesNumeris = 0;

    while (getline(failas, eilute)) {
        eilutesNumeris++;

        // Windows formato failo eilutės gale gali likti '\r'.
        if (!eilute.empty() && eilute.back() == '\r') {
            eilute.pop_back();
        }

        if (eilute.empty() ||
            (eilutesNumeris == 1 && eilute == "Patiekalo pavadinimas,Kaina (EUR)")) {
            continue;
        }

        stringstream eilutesSrautas(eilute);
        menuItemType patiekalas;
        getline(eilutesSrautas, patiekalas.menuItem, ',');

        if (patiekalas.menuItem.empty() || !(eilutesSrautas >> patiekalas.menuPrice) ||
            patiekalas.menuPrice <= 0) {
            cout << "Klaida: netinkami meniu duomenys " << eilutesNumeris << " eilutėje.\n";
            return false;
        }

        eilutesSrautas >> ws;
        if (!eilutesSrautas.eof()) {
            cout << "Klaida: netinkama kaina " << eilutesNumeris << " eilutėje.\n";
            return false;
        }

        menuList.push_back(patiekalas);
    }

    if (failas.bad() || menuList.empty()) {
        cout << "Klaida: nepavyko nuskaityti patiekalų iš menu.txt.\n";
        return false;
    }

    return true;
}

void showMenu(const vector<menuItemType>& menuList) {
    cout << "--- PUSRYČIŲ MENIU ---\n";
    cout << fixed << setprecision(2);

    for (size_t i = 0; i < menuList.size(); i++) {
        cout << i + 1 << ". " << menuList[i].menuItem
             << " - " << menuList[i].menuPrice << " EUR\n";
    }

    cout << "\nPasirinkite patiekalo numerį ir įveskite porcijų skaičių.\n";
    cout << "Pasirinkę tą patį patiekalą, pakeisite jo porcijų skaičių.\n";
    cout << "Įveskite 0, kai baigsite užsakymą.\n";
}

bool ivestiSkaiciu(const string& klausimas, int maziausias, int didziausias, int& skaicius) {
    string eilute;

    while (true) {
        cout << klausimas;
        if (!getline(cin, eilute)) {
            return false;
        }

        stringstream ivestis(eilute);
        char papildomas;

        if ((ivestis >> skaicius) && !(ivestis >> papildomas) &&
            skaicius >= maziausias && skaicius <= didziausias) {
            return true;
        }

        cout << "Klaida: įveskite sveikąjį skaičių nuo " << maziausias
             << " iki " << didziausias << ".\n";
    }
}

bool ivestiUzsakyma(const vector<menuItemType>& menuList, vector<int>& porcijos) {
    const int patiekaluKiekis = static_cast<int>(menuList.size());
    int numeris;

    while (ivestiSkaiciu("Patiekalo numeris (0 – baigti): ", 0, patiekaluKiekis, numeris)) {
        if (numeris == 0) {
            return true;
        }

        int kiekis;
        cout << "Pasirinkta: " << menuList[numeris - 1].menuItem << "\n";
        if (!ivestiSkaiciu("Porcijų skaičius: ", 1, numeric_limits<int>::max(), kiekis)) {
            return false;
        }

        porcijos[numeris - 1] = kiekis;
    }

    return false;
}

bool printCheck(const vector<menuItemType>& menuList, const vector<int>& porcijos) {
    const int PVM_PROCENTAI = 21;
    double tarpineSuma = 0.0;
    bool yraPatiekalu = false;
    ostringstream saskaita;

    saskaita << fixed << setprecision(2);
    saskaita << "--- UŽSAKYMO SĄSKAITA ---\n\n";

    for (size_t i = 0; i < menuList.size(); i++) {
        if (porcijos[i] > 0) {
            double eilutesSuma = porcijos[i] * menuList[i].menuPrice;
            tarpineSuma += eilutesSuma;
            yraPatiekalu = true;

            saskaita << porcijos[i] << " x " << menuList[i].menuItem
                     << " - " << eilutesSuma << " EUR\n";
        }
    }

    if (!yraPatiekalu) {
        cout << "\nNepasirinktas nė vienas patiekalas.\n";
        return true;
    }

    // PVM suapvalinamas iki vieno cento.
    double tarpineSumaCentais = round(tarpineSuma * 100.0);
    double pvmCentais = round(tarpineSumaCentais * PVM_PROCENTAI / 100.0);
    double pvm = pvmCentais / 100.0;
    double galutineSuma = tarpineSuma + pvm;

    saskaita << "\nTarpinė suma: " << tarpineSuma << " EUR\n";
    saskaita << "PVM (" << PVM_PROCENTAI << " %): " << pvm << " EUR\n";
    saskaita << "Galutinė suma: " << galutineSuma << " EUR\n";

    string saskaitosTekstas = saskaita.str();
    cout << "\n" << saskaitosTekstas;

    ofstream failas("receipt.txt");
    if (!failas.is_open()) {
        cerr << "Klaida: nepavyko atidaryti receipt.txt įrašymui.\n";
        return false;
    }

    failas << saskaitosTekstas;
    failas.close();
    if (!failas) {
        cerr << "Klaida: nepavyko įrašyti sąskaitos į receipt.txt.\n";
        return false;
    }

    cout << "\nSąskaita išsaugota faile receipt.txt.\n";
    return true;
}

int main() {
    vector<menuItemType> menuList;

    if (!getData(menuList)) {
        return 1;
    }

    showMenu(menuList);
    vector<int> porcijos(menuList.size(), 0);

    if (!ivestiUzsakyma(menuList, porcijos)) {
        cout << "\nUžsakymas nutrauktas.\n";
        return 0;
    }

    if (!printCheck(menuList, porcijos)) {
        return 1;
    }

    return 0;
}
