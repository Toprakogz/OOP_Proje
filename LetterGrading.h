// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: AA-FF harf notu tablosunu uygulayan LetterGrading sinifi.

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const;
    string getName() const;
    GradingPolicy* clone() const;
};

#endif
