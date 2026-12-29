// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: 100 + bonusLimit uzerinden degerlendirilen Project sinifi.

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
    double bonusLimit; // Istege bagli ek puan siniri (ornegin 10)

public:
    Project(const string& name, double weight, double bonusLimit = 0.0);

    double getBonusLimit() const;
    double getMaxScore() const;
    double contribution(double score) const;
    Assessment* clone() const;
};

#endif
