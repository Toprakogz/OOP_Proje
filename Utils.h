// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: Template ID arama fonksiyonlari ve iki ondaliga yuvarlama yardimcisi.

#ifndef UTILS_H
#define UTILS_H

#include <cmath>
#include <vector>
using namespace std;

// Pointer tutan vector icinde getID() ile arama yapar (template)
template <typename T>
T* findPtrByID(const vector<T*>& list, int id) {
    for (int i = 0; i < (int)list.size(); i++) {
        if (list[i] != 0 && list[i]->getID() == id) {
            return list[i];
        }
    }
    return 0;
}

// Nesne tutan vector icinde getID() ile arama yapar (template)
template <typename T>
T* findObjByID(vector<T>& list, int id) {
    for (int i = 0; i < (int)list.size(); i++) {
        if (list[i].getID() == id) {
            return &list[i];
        }
    }
    return 0;
}

// Pozitif sayiyi iki ondalik basamaga yuvarlar (ornek: 89.996 -> 90.00)
inline double roundTwoDecimals(double value) {
    double rounded = floor(value * 100.0 + 0.5) / 100.0;
    if (fabs(rounded) < 1e-9) {
        return 0.0;
    }
    return rounded;
}

#endif
