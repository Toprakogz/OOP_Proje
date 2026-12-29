// Yazan: Begüm Sağlam 152120241091
// Tarih: 20.12.2026
// Aciklama: Bir ogrencinin bir derse kaydini ve notlarini tutan Enrollment
// sinifi.

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <string>
#include <vector>
using namespace std;

class Student;
class Assessment;

class Enrollment {
private:
  Student *student;      // Notlar hangi ogrenciye ait oldugunu tutar
  vector<double> scores; // Ogrencinin her bir assessment puanlari listesi
  double average;        // Agirlikli ortalama
  string letterGrade;    // Harf notu

public:
  Enrollment(Student *student, int assessmentCount);

  Student *getStudent() const;
  const vector<double> &getScores() const;
  double getAverage() const;
  string getLetterGrade() const;

  void setScore(int index, double score);
  void addScoreSlot(); // Yeni degerlendirme eklendiginde 0.0 ekler
  double calculateAverage(const vector<Assessment *> &assessments);
  void setLetterGrade(const string &g);
};

#endif
