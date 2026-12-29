// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Assessment, Exam, Homework, Project ve GradingPolicy test programi.

#include "../src/Error.h"
#include "../src/Exam.h"
#include "../src/Homework.h"
#include "../src/LetterGrading.h"
#include "../src/PassFailGrading.h"
#include "../src/Project.h"
#include <cassert>
#include <cmath>
#include <iostream>

static bool nearEqual(double a, double b) {
    return std::fabs(a - b) < 1e-6;
}

int main() {
    // Exam testleri
    Exam midterm("Vize", 30.0, 0.0);
    Exam finalExam("Final", 50.0, 40.0);
    assert(nearEqual(midterm.getMaxScore(), 100.0));
    assert(nearEqual(midterm.contribution(70.0), 21.0));
    assert(nearEqual(finalExam.contribution(60.0), 30.0));
    assert(finalExam.isPassing(40.0) == true);
    assert(finalExam.isPassing(39.9) == false);
    std::cout << "[PASS] Exam katki ve minScore testleri\n";

    // Homework testleri
    Homework hw("Odev", 20.0, 10.0);
    assert(nearEqual(hw.getMaxScore(), 10.0));
    assert(nearEqual(hw.contribution(8.0), 16.0));
    bool invalidHw = false;
    try {
        hw.validateScore(11.0);
    } catch (const Error&) {
        invalidHw = true;
    }
    assert(invalidHw);
    std::cout << "[PASS] Homework katki ve gecersiz not reddi testi\n";

    // Project testleri
    Project proj("Proje", 25.0, 10.0);
    assert(nearEqual(proj.getMaxScore(), 110.0));
    proj.validateScore(108.0);
    assert(nearEqual(proj.contribution(100.0), 25.0));
    bool invalidProj = false;
    try {
        proj.validateScore(111.0);
    } catch (const Error&) {
        invalidProj = true;
    }
    assert(invalidProj);
    std::cout << "[PASS] Project bonus siniri testi\n";

    // Negatif / 0 agirlik reddi
    bool badWeight = false;
    try {
        Exam bad("Hatali", 0.0);
    } catch (const Error&) {
        badWeight = true;
    }
    assert(badWeight);
    std::cout << "[PASS] Gecersiz agirlik reddi testi\n";

    // LetterGrading testleri (yuvarlama sinirlari ve passed=false dahil)
    LetterGrading lg;
    assert(lg.letterFor(90.0, true) == "AA");
    assert(lg.letterFor(89.99, true) == "BA");
    assert(lg.letterFor(89.996, true) == "AA");
    assert(lg.letterFor(67.0, true) == "DC");
    assert(lg.letterFor(95.0, false) == "FF");
    assert(lg.letterFor(49.99, true) == "FF");
    std::cout << "[PASS] LetterGrading tablo ve yuvarlama testleri\n";

    // PassFailGrading testleri
    PassFailGrading pfg;
    assert(pfg.letterFor(60.0, true) == "YT");
    assert(pfg.letterFor(59.99, true) == "YZ");
    assert(pfg.letterFor(85.0, false) == "YZ");
    std::cout << "[PASS] PassFailGrading YT/YZ testleri\n";

    std::cout << "Tum Assessment/GradingPolicy testleri basariyla gecti.\n";
    return 0;
}
