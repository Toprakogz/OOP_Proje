// Yazan: Begüm Sağlam 152120241091
// Tarih: 20.12.2026
// Aciklama: Course ve Enrollment siniflari ile 4 temel kuralin test programi.

#include "../src/Course.h"
#include "../src/Error.h"
#include "../src/Exam.h"
#include "../src/Homework.h"
#include "../src/Instructor.h"
#include "../src/LetterGrading.h"
#include "../src/Student.h"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
  Instructor inst(1, "Yunus Sabri Kırca", "yskirca", "1234", "Dr.");
  Student s1(1001, "Ali Kaya", "akaya", "12345", 30);
  Student s2(1002, "Ayşe Demir", "ademir", "12345", 30);
  Student s3(1003, "Begüm Sağlam", "bsaglam", "12345", 30);

  Course c(101, "OOP I", 4, 2, &inst, new LetterGrading());

  // Kayit + cift kayit + kapasite testi (Kural 1)
  c.enroll(&s1);
  bool duplicate = false;
  try {
    c.enroll(&s1);
  } catch (const Error &) {
    duplicate = true;
  }
  assert(duplicate);
  std::cout << "[PASS] Cift kayit engellendi\n";

  c.enroll(&s2);
  bool full = false;
  try {
    c.enroll(&s3);
  } catch (const Error &) {
    full = true;
  }
  assert(full);
  assert((int)c.getEnrollments().size() == 2);
  std::cout << "[PASS] Kapasite siniri engellendi\n";

  // Degerlendirme agirlik kurallari (Kural 3)
  c.addAssessment(new Exam("Vize", 30.0, 0.0));
  c.addAssessment(new Homework("Odev", 20.0, 10.0));

  bool earlyStart = false;
  try {
    c.startGrading();
  } catch (const Error &) {
    earlyStart = true;
  }
  assert(earlyStart);
  assert(c.getStatus() == Open);
  std::cout << "[PASS] Eksik agirlikla not girisi baslatilamadi\n";

  Exam *tooHeavy = new Exam("AgirSinav", 60.0);
  bool overWeight = false;
  try {
    c.addAssessment(tooHeavy);
  } catch (const Error &) {
    overWeight = true;
  }
  delete tooHeavy;
  assert(overWeight);
  std::cout << "[PASS] 100'u asan agirlik reddedildi\n";

  c.addAssessment(new Exam("Final", 50.0, 40.0));

  // Open iken not girisi reddedilmeli (Kural 4)
  bool scoreWhileOpen = false;
  try {
    c.enterScore(1001, 0, 70.0);
  } catch (const Error &) {
    scoreWhileOpen = true;
  }
  assert(scoreWhileOpen);
  std::cout << "[PASS] Open durumunda not girisi engellendi\n";

  c.startGrading();
  assert(c.getStatus() == Grading);

  // Grading iken kayit/drop reddedilmeli (Kural 4)
  bool dropWhileGrading = false;
  try {
    c.drop(1001);
  } catch (const Error &) {
    dropWhileGrading = true;
  }
  assert(dropWhileGrading);
  std::cout << "[PASS] Grading durumunda kayit degisikligi engellendi\n";

  // PDF ornek notlarini gir
  c.enterScore(1001, 0, 70.0);
  c.enterScore(1001, 1, 8.0);
  c.enterScore(1001, 2, 60.0);

  c.enterScore(1002, 0, 85.0);
  c.enterScore(1002, 1, 10.0);
  c.enterScore(1002, 2, 35.0);

  c.finalizeGrades();
  assert(c.getStatus() == Finalized);
  assert(std::fabs(c.findEnrollment(1001)->getAverage() - 67.0) < 1e-6);
  assert(c.findEnrollment(1001)->getLetterGrade() == "DC");
  assert(std::fabs(c.findEnrollment(1002)->getAverage() - 63.0) < 1e-6);
  assert(c.findEnrollment(1002)->getLetterGrade() == "FF");
  std::cout << "[PASS] Ortalama ve harf notu hesabi PDF ornegi ile eslesti\n";

  // Finalized iken not degisikligi reddedilmeli
  bool editAfterFinal = false;
  try {
    c.enterScore(1001, 0, 100.0);
  } catch (const Error &) {
    editAfterFinal = true;
  }
  assert(editAfterFinal);
  std::cout << "[PASS] Finalized durumunda not degisikligi engellendi\n";

  // Copy constructor ve operator= testi
  Course copyCourse = c;
  assert(copyCourse.getTotalWeight() == 100.0);
  assert(copyCourse.findEnrollment(1001)->getLetterGrade() == "DC");
  Course assignedCourse(999, "Temp", 1, 1, &inst, new LetterGrading());
  assignedCourse = c;
  assert(assignedCourse.getID() == 101);
  assert(assignedCourse.findEnrollment(1002)->getLetterGrade() == "FF");
  std::cout << "[PASS] Course copy constructor ve operator= testi\n";

  c.printGradeList();
  std::cout << "\nTum Course/Enrollment testleri basariyla gecti.\n";
  return 0;
}
