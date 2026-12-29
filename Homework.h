// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: maxScore uzerinden notlandirilan Homework (odev) sinifi.

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
    double maxScore; // Odevin en yuksek notu (ornegin 10)

public:
    Homework(const string& name, double weight, double maxScore);

    double getMaxScore() const;
    double contribution(double score) const;
    Assessment* clone() const;
};

#endif
