// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: LetterGrading sinifi gerceklemesi.

#include "LetterGrading.h"
#include "Utils.h"
using namespace std;

string LetterGrading::letterFor(double average, bool passed) const {
    // Herhangi bir sinavda asgari kosul saglanmadiysa not FF olur
    if (!passed) {
        return "FF";
    }

    // Harf notu iki ondaliga yuvarlanmis ortalamaya gore belirlenir
    double avg = roundTwoDecimals(average);

    if (avg >= 90.0) return "AA";
    if (avg >= 85.0) return "BA";
    if (avg >= 80.0) return "BB";
    if (avg >= 75.0) return "CB";
    if (avg >= 70.0) return "CC";
    if (avg >= 65.0) return "DC";
    if (avg >= 60.0) return "DD";
    if (avg >= 50.0) return "FD";
    return "FF";
}

string LetterGrading::getName() const {
    return "Harf Notu (AA-FF)";
}

GradingPolicy* LetterGrading::clone() const {
    return new LetterGrading(*this);
}
