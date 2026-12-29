// Yazan: Begüm Sağlam 152120241091
// Tarih: 20.12.2026
// Aciklama: Enrollment sinifi gerceklemesi.
// Bir ogrencinin bir ders icin Vize, Ödev, Final puanları, ortalaması
// ve harf notunu tek bir yerde tutar.

#include "Enrollment.h"
#include "Assessment.h"
#include "Error.h"
#include "Utils.h"
using namespace std;

Enrollment::Enrollment(Student *student, int assessmentCount)
    : student(student), scores(assessmentCount, 0.0), average(0.0),
      letterGrade("-") {}

Student *Enrollment::getStudent() const { return student; }

const vector<double> &Enrollment::getScores() const { return scores; }

double Enrollment::getAverage() const { return average; }

string Enrollment::getLetterGrade() const { return letterGrade; }

void Enrollment::setScore(int index, double score) {
  if (index < 0 || index >= (int)scores.size()) {
    throw Error("Gecersiz degerlendirme indeksi.");
  }
  scores[index] = score;
}

void Enrollment::addScoreSlot() {
  // Girilmemis not 0 sayilir
  // indeksler kaymasın diye
  scores.push_back(0.0);
}

double Enrollment::calculateAverage(const vector<Assessment *> &assessments) {
  double total = 0.0;
  for (int i = 0; i < (int)assessments.size(); i++) {
    double score;

    if (i < (int)scores.size()) {
      // scores assessments tan kısa kalırsa diye
      score = scores[i];
    } else {
      score = 0.0;
    }
    total += assessments[i]->contribution(score);
  }

  // Ortalama 100'u gecerse 100 alinir ve iki ondaliga yuvarlanir
  if (total > 100.0) {
    total = 100.0;
  }
  average = roundTwoDecimals(total);
  return average;
}

void Enrollment::setLetterGrade(const string &g) { letterGrade = g; }
