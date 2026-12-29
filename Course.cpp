// Yazan: Begüm Sağlam 152120241091
// Tarih: 20.12.2026
// Aciklama: Course sinifi gerceklemesi (kural kontrolleri, copy constructor ve
// operator= dahil). Bir dersin kredisini, kontenjanını, hocasını,
// sınavlarını/ödevlerini, kayıtlı öğrencilerini ve notlandırma kuralını tutan
// sınıftır.

#include "Course.h"
#include "Error.h"
#include "Instructor.h"
#include "Student.h"
#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

Course::Course(int courseID, const string &name, int credits, int capacity,
               Instructor *instructor, GradingPolicy *policy)
    : courseID(courseID), name(name), credits(credits), capacity(capacity),
      status(Open), instructor(instructor), policy(policy) {
  if (credits <= 0) {
    throw Error("Ders kredisi 0'dan buyuk olmalidir.");
  }
  if (capacity <= 0) {
    throw Error("Ders kapasitesi 0'dan buyuk olmalidir.");
  }
}

// Derin kopyalama (deep copy): pointer uyeleri yeni nesneler olarak kopyalanir
Course::Course(const Course &other)
    : courseID(other.courseID), name(other.name), credits(other.credits),
      capacity(other.capacity), status(other.status),
      instructor(other.instructor), enrollments(other.enrollments), policy(0) {
  copyOwnedPointers(other);
}

// Atama operatoru (operator overloading)
Course &Course::operator=(const Course &other) {
  if (this == &other) {
    return *this;
  }
  clearOwnedPointers();
  courseID = other.courseID;
  name = other.name;
  credits = other.credits;
  capacity = other.capacity;
  status = other.status;
  instructor = other.instructor;
  enrollments = other.enrollments;
  copyOwnedPointers(other);
  return *this;
}

Course::~Course() { clearOwnedPointers(); }

void Course::clearOwnedPointers() {
  for (int i = 0; i < (int)assessments.size(); i++) {
    delete assessments[i];
  }
  assessments.clear();
  delete policy;
  policy = 0;
}

void Course::copyOwnedPointers(const Course &other) {
  assessments.clear();
  for (int i = 0; i < (int)other.assessments.size(); i++) {
    if (other.assessments[i] != 0) {
      assessments.push_back(other.assessments[i]->clone());
    }
  }
  if (other.policy != 0) {
    policy = other.policy->clone();
  } else {
    policy = 0;
  }
}

int Course::getID() const { return courseID; }

string Course::getName() const { return name; }

int Course::getCredits() const { return credits; }

int Course::getCapacity() const { return capacity; }

CourseStatus Course::getStatus() const { return status; }

Instructor *Course::getInstructor() const { return instructor; }

const vector<Assessment *> &Course::getAssessments() const {
  return assessments;
}

const vector<Enrollment> &Course::getEnrollments() const { return enrollments; }

GradingPolicy *Course::getPolicy() const { return policy; }

double Course::getTotalWeight() const {
  double sum = 0.0;
  for (int i = 0; i < (int)assessments.size(); i++) {
    if (assessments[i] != 0) {
      sum += assessments[i]->getWeight();
    }
  }
  return sum;
}

Enrollment *Course::findEnrollment(int studentID) {
  for (int i = 0; i < (int)enrollments.size(); i++) {
    if (enrollments[i].getStudent() != 0 &&
        enrollments[i].getStudent()->getID() == studentID) {
      return &enrollments[i];
    }
  }
  return 0;
}

const Enrollment *Course::findEnrollment(int studentID) const {
  for (int i = 0; i < (int)enrollments.size(); i++) {
    if (enrollments[i].getStudent() != 0 &&
        enrollments[i].getStudent()->getID() == studentID) {
      return &enrollments[i];
    }
  }
  return 0;
}

void Course::addAssessment(Assessment *a) {
  if (a == 0) {
    throw Error("Gecersiz (bos) degerlendirme eklenemez.");
  }
  // Kural 4: Degerlendirmeler yalnizca ders Open iken degisir
  if (status != Open) {
    throw Error("Degerlendirme yalnizca ders Acik (Open) iken eklenebilir.");
  }
  // Kural 3: Toplam agirlik 100'u asamaz
  if (getTotalWeight() + a->getWeight() > 100.0 + 1e-6) {
    throw Error("Toplam degerlendirme agirligi 100'u asamaz.");
  }

  assessments.push_back(a);
  // Onceden kayitli ogrencilerin not vektorlerine yeni degerlendirme icin 0.0
  // ekle
  for (int i = 0; i < (int)enrollments.size(); i++) {
    enrollments[i].addScoreSlot();
  }
}

void Course::setPolicy(GradingPolicy *p) {
  if (p == 0) {
    throw Error("Gecersiz (bos) notlandirma politikasi atanamaz.");
  }
  // Kural 4: Politika yalnizca ders Open iken degisir
  if (status != Open) {
    throw Error("Notlandirma politikasi yalnizca ders Acik (Open) iken "
                "degistirilebilir.");
  }

  delete policy;
  policy = p;
}

void Course::enroll(Student *s) {
  if (s == 0) {
    throw Error("Gecersiz ogrenci.");
  }
  // Kural 4: Kayitlar yalnizca ders Open iken degisir
  if (status != Open) {
    throw Error("Bu derse su anda kayit yapilamaz (ders Acik degil).");
  }
  // Kural 1: Ayni ogrenci ayni derse en fazla bir kez kayitli olur
  if (findEnrollment(s->getID()) != 0) {
    throw Error("Bu ogrenci zaten bu derse kayitli.");
  }
  // Kural 1: Ogrenci sayisi kapasiteyi asamaz
  if ((int)enrollments.size() >= capacity) {
    throw Error("Ders kapasitesi dolu.");
  }

  enrollments.push_back(Enrollment(s, (int)assessments.size()));
}

void Course::drop(int studentID) {
  // Kural 4: Kayitlar yalnizca ders Open iken degisir
  if (status != Open) {
    throw Error("Ders yalnizca Acik (Open) durumundayken birakilabilir.");
  }

  for (int i = 0; i < (int)enrollments.size(); i++) {
    if (enrollments[i].getStudent() != 0 &&
        enrollments[i].getStudent()->getID() == studentID) {
      enrollments.erase(enrollments.begin() + i);
      return;
    }
  }
  throw Error("Ogrenci bu derse kayitli degil.");
}

void Course::startGrading() {
  // Kural 4: Sadece Open -> Grading gecisi yapilabilir
  if (status != Open) {
    throw Error(
        "Not girisi yalnizca Acik (Open) durumdaki bir derste baslatilabilir.");
  }
  if (policy == 0) {
    throw Error("Not girisi baslatilmadan once notlandirma politikasi "
                "belirlenmelidir.");
  }
  // Kural 3: Toplam agirlik tam 100 olmalidir
  if (fabs(getTotalWeight() - 100.0) > 1e-6) {
    throw Error("Not girisi baslatmak icin toplam agirlik tam 100 olmalidir.");
  }

  status = Grading;
}

void Course::enterScore(int studentID, int index, double score) {
  // Kural 4: Notlar yalnizca Grading iken girilir
  if (status != Grading) {
    throw Error(
        "Notlar yalnizca Not Girisi (Grading) durumundayken girilebilir.");
  }

  Enrollment *enrollment = findEnrollment(studentID);
  if (enrollment == 0) {
    throw Error("Ogrenci bu derse kayitli degil.");
  }
  if (index < 0 || index >= (int)assessments.size()) {
    throw Error("Gecersiz degerlendirme indeksi.");
  }

  assessments[index]->validateScore(score);
  enrollment->setScore(index, score);
}

void Course::finalizeGrades() {
  // Kural 4: Sadece Grading -> Finalized gecisi yapilabilir
  if (status != Grading) {
    throw Error("Notlar yalnizca Not Girisi (Grading) durumundayken "
                "kesinlestirilebilir.");
  }
  if (policy == 0) {
    throw Error("Dersin notlandirma politikasi tanimli degil.");
  }

  for (int i = 0; i < (int)enrollments.size(); i++) {
    double avg = enrollments[i].calculateAverage(assessments);
    bool passed = true;

    const vector<double> &scores = enrollments[i].getScores();
    for (int j = 0; j < (int)assessments.size(); j++) {
      double score = (j < (int)scores.size()) ? scores[j] : 0.0;
      if (!assessments[j]->isPassing(score)) {
        passed = false;
      }
    }

    enrollments[i].setLetterGrade(policy->letterFor(avg, passed));
  }

  status = Finalized;
}

void Course::printGradeList() const {
  cout << "\n"
       << courseID << " " << name << " (" << statusToString(status) << ")"
       << endl;

  if (enrollments.empty()) {
    cout << "Bu derste kayitli ogrenci bulunmuyor." << endl;
    return;
  }

  cout << left << setw(7) << "No" << setw(18) << "Ad Soyad";
  for (int j = 0; j < (int)assessments.size(); j++) {
    cout << right << setw(10) << assessments[j]->getName().substr(0, 9);
  }
  cout << right << setw(10) << "Ortalama" << setw(7) << "Harf" << endl;

  cout << fixed << setprecision(2);
  for (int i = 0; i < (int)enrollments.size(); i++) {
    const Student *s = enrollments[i].getStudent();
    const vector<double> &scores = enrollments[i].getScores();

    cout << left << setw(7) << s->getID() << setw(18) << s->getName();

    for (int j = 0; j < (int)assessments.size(); j++) {
      double val = (j < (int)scores.size()) ? scores[j] : 0.0;
      cout << right << setw(10) << val;
    }

    if (status == Finalized) {
      cout << right << setw(10) << enrollments[i].getAverage() << setw(7)
           << enrollments[i].getLetterGrade() << endl;
    } else {
      cout << right << setw(10) << "-" << setw(7) << "-" << endl;
    }
  }
}

void Course::printProperties() const {
  string instName = (instructor != 0)
                        ? (instructor->getTitle() + " " + instructor->getName())
                        : "Atanmamis";
  string policyName = (policy != 0) ? policy->getName() : "Belirlenmemis";

  cout << courseID << " - " << name << " | Kredi: " << credits
       << " | Kapasite: " << enrollments.size() << "/" << capacity
       << " | Durum: " << statusToString(status)
       << " | Ogretim Elemani: " << instName << " | Politika: " << policyName
       << " | Toplam Agirlik: %" << fixed << setprecision(0) << getTotalWeight()
       << endl;
}
