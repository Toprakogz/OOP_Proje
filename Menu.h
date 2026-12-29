// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Ek puan icin nesne olarak tasarlanan sade konsol Menu sinifi.

#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>
using namespace std;

class Menu {
private:
    string title;
    vector<string> options;
    string exitLabel;

public:
    Menu(const string& title, const string& exitLabel = "Cikis");

    void addOption(const string& option);
    int showAndGetChoice() const;
    int getExitChoice() const;

    // Kullanicidan guvenli girdi almak icin statik yardimci fonksiyonlar
    static int readInt(const string& prompt);
    static double readDouble(const string& prompt);
    static string readString(const string& prompt);
    static string readLine(const string& prompt);
};

#endif
