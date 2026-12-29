// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Menu sinifi ve girdi yardimcilarinin gerceklemesi.

#include "Menu.h"
#include <iostream>
#include <limits>
using namespace std;

Menu::Menu(const string& title, const string& exitLabel)
    : title(title), exitLabel(exitLabel) {}

void Menu::addOption(const string& option) {
    options.push_back(option);
}

int Menu::getExitChoice() const {
    return (int)options.size() + 1;
}

int Menu::showAndGetChoice() const {
    cout << "\n--- " << title << " ---" << endl;
    for (int i = 0; i < (int)options.size(); i++) {
        cout << (i + 1) << ". " << options[i] << endl;
    }
    cout << getExitChoice() << ". " << exitLabel << endl;
    return readInt("Seciminiz: ");
}

int Menu::readInt(const string& prompt) {
    int value = 0;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            return -1;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gecersiz giris! Lutfen bir tam sayi giriniz." << endl;
    }
}

double Menu::readDouble(const string& prompt) {
    double value = 0.0;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            return 0.0;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gecersiz giris! Lutfen bir sayi giriniz." << endl;
    }
}

string Menu::readString(const string& prompt) {
    string word;
    cout << prompt;
    cin >> word;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return word;
}

string Menu::readLine(const string& prompt) {
    string line;
    cout << prompt;
    getline(cin, line);
    return line;
}
