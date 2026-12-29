// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Exam sinifi gerceklemesi.

#include "Exam.h"
#include "Error.h"
using namespace std;

Exam::Exam(const string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0.0 || minScore > 100.0) {
        throw Error("Sinav alt siniri (minScore) 0 ile 100 arasinda olmalidir.");
    }
}

double Exam::getMinScore() const {
    return minScore;
}

double Exam::getMaxScore() const {
    return 100.0;
}

double Exam::contribution(double score) const {
    return getWeight() * score / 100.0;
}

bool Exam::isPassing(double score) const {
    return score >= minScore;
}

Assessment* Exam::clone() const {
    return new Exam(*this);
}
