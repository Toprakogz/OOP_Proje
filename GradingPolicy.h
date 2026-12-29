// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Notlandirma politikalari icin abstract base class (Strategy Pattern).

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>
using namespace std;

class GradingPolicy {
public:
    virtual ~GradingPolicy() {}

    // Ortalamayi ve gecip gecmeme durumunu harf notuna cevirir
    virtual string letterFor(double average, bool passed) const = 0;

    // Politikanin adini dondurur
    virtual string getName() const = 0;

    // Course kopyalanirken yeni nesne olusturmak icin
    virtual GradingPolicy* clone() const = 0;
};

#endif
