// Yazan: Begüm Sağlam 152120241091
// Tarih: 20.12.2026
// Aciklama: Dersi, degerlendirmelerini, kayitlarini ve durum kurallarini
// yoneten Course sinifi.

#ifndef COURSE_H
#define COURSE_H

#include "Assessment.h"
#include "CourseStatus.h"
#include "Enrollment.h"
#include "GradingPolicy.h"
#include <string>
#include <vector>
using namespace std;

class Instructor;
class Student;

class Course {
private:
  int courseID;           // Ders kodu
  string name;            // Ders adi
  int credits;            // Ders kredisi
  int capacity;           // Sinif kontenjani
  CourseStatus status;    // Ders asamasi
  Instructor *instructor; // Dersin hocasi
  vector<Assessment *>
      assessments; // Bu derste yapilacak tum sinav, odev ve projelerin listesi
  vector<Enrollment> enrollments;
  GradingPolicy *policy; // Dersin notlandirilma politikasi(LetterGrading veya
                         // PassFailGrading)

  void clearOwnedPointers(); // Pointer temizligi (policy ve assessments)
  void copyOwnedPointers(const Course &other); // Kopya fonksiyonu

public:
  Course(int courseID, const string &name, int credits, int capacity,
         Instructor *instructor, GradingPolicy *policy = 0);
  Course(const Course &other); // Copy constructor (pointer uyeleri icin)
  Course &
  operator=(const Course &other); // Atama operatoru (operator overloading)
  ~Course();

  int getID() const;
  string getName() const;
  int getCredits() const;
  int getCapacity() const;
  CourseStatus getStatus() const;
  Instructor *getInstructor() const;
  const vector<Assessment *> &getAssessments() const;
  const vector<Enrollment> &getEnrollments() const;
  GradingPolicy *getPolicy() const;
  double getTotalWeight() const;

  Enrollment *findEnrollment(int studentID);
  const Enrollment *findEnrollment(int studentID) const;

  // UML metodlari (Kural 1, 3 ve 4 burada korunur)
  void addAssessment(Assessment *a);
  void setPolicy(GradingPolicy *p);
  void enroll(Student *s);
  void drop(int studentID);
  void startGrading();
  void enterScore(int studentID, int index, double score);
  void finalizeGrades();
  void printGradeList() const;
  void printProperties() const;
};

#endif
