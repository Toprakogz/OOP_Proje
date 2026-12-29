// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: YT/YZ notlandirma politikasini uygulayan PassFailGrading sinifi.

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const;
    string getName() const;
    GradingPolicy* clone() const;
};

#endif
