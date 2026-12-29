// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: 100 uzerinden degerlendirilen Exam (sinav) sinifi.

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
    double minScore; // Gecmek icin gereken en dusuk not (alt sinir yoksa 0)

public:
    Exam(const string& name, double weight, double minScore = 0.0);

    double getMinScore() const;
    double getMaxScore() const;
    double contribution(double score) const;
    bool isPassing(double score) const;
    Assessment* clone() const;
};

#endif
