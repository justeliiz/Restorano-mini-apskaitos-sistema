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
    getline(failas, eilute); // Pirmoji failo eilutė yra antraštė.
    int eilutesNumeris = 1;

    while (getline(failas, eilute)) {
        eilutesNumeris++;

        if (eilute.empty()) {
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

    cout << "\n--- PASIRINKTI PATIEKALAI ---\n";
    bool uzsakymasTuscias = true;

    for (size_t i = 0; i < menuList.size(); i++) {
        if (porcijos[i] > 0) {
            cout << porcijos[i] << " x " << menuList[i].menuItem << "\n";
            uzsakymasTuscias = false;
        }
    }

    if (uzsakymasTuscias) {
        cout << "Nepasirinktas nė vienas patiekalas.\n";
    }

    return 0;
}
