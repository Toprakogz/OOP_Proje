// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Project sinifi gerceklemesi.

#include "Project.h"
#include "Error.h"
using namespace std;

Project::Project(const string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw Error("Proje ek puan siniri (bonusLimit) negatif olamaz.");
    }
}

double Project::getBonusLimit() const {
    return bonusLimit;
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const {
    return getWeight() * score / 100.0;
}

Assessment* Project::clone() const {
    return new Project(*this);
}
