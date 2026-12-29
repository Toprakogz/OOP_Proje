// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Assessment abstract sinifi gerceklemesi.

#include "Assessment.h"
#include "Error.h"
using namespace std;
// Kurucu: Degerlendirme adi ve agirligini baslatir gecersiz degerlerde hata gonderir
Assessment::Assessment(const string& name, double weight)
    : name(name), weight(weight) {
    if (name.empty()) {
        throw Error("Degerlendirme adi bos olamaz.");
    }
    if (weight <= 0.0 || weight > 100.0) {
        throw Error("Degerlendirme agirligi 0 ile 100 arasinda olmalidir (0 haric).");
    }
}
// Degerlendirme adini dondurur
string Assessment::getName() const {
    return name;
}
// Degerlendirme agirligini dondurur
double Assessment::getWeight() const {
    return weight;
}
// Verilen puanin [0, getMaxScore()] araliginda olup olmadigini denetler.
void Assessment::validateScore(double score) const {
    double maxScore = getMaxScore();
    if (score < 0.0 || score > maxScore) {
        throw Error(name + " notu gecerli aralikta degil.");
    }
}

bool Assessment::isPassing(double score) const {
    (void)score;
    return true;
}
