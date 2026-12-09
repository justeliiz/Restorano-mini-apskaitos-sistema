#include <fstream>
#include <iomanip>
#include <iostream>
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
}

int main() {
    vector<menuItemType> menuList;

    if (!getData(menuList)) {
        return 1;
    }

    showMenu(menuList);
    return 0;
}
