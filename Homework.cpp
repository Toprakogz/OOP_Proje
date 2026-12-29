// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Homework sinifi gerceklemesi.

#include "Homework.h"
#include "Error.h"
using namespace std;

Homework::Homework(const string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (maxScore <= 0.0) {
        throw Error("Odev en yuksek notu (maxScore) 0'dan buyuk olmalidir.");
    }
}

double Homework::getMaxScore() const {
    return maxScore;
}

double Homework::contribution(double score) const {
    return getWeight() * score / maxScore;
}

Assessment* Homework::clone() const {
    return new Homework(*this);
}
