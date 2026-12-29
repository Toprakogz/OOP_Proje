// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: PassFailGrading sinifi gerceklemesi.

#include "PassFailGrading.h"
#include "Utils.h"
using namespace std;

string PassFailGrading::letterFor(double average, bool passed) const {
    // Ortalama en az 60 ve asgari kosullar saglandiysa YT, degilse YZ
    double avg = roundTwoDecimals(average);
    if (passed && avg >= 60.0) {
        return "YT";
    }
    return "YZ";
}

string PassFailGrading::getName() const {
    return "Gecti/Kaldi (YT-YZ)";
}

GradingPolicy* PassFailGrading::clone() const {
    return new PassFailGrading(*this);
}
