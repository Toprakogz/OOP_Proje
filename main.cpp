// Yazan: Begüm Sağlam 152120241091
// Tarih: 20.12.2026
// Aciklama: Ders Kayit ve Not Sistemi ana programi ve ornek verilerin
// olusturulmasi.

#include "Course.h"
#include "Department.h"
#include "Error.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "Menu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include <iostream>
using namespace std;

// PDF gereksinimi: en az 2 ogretim elemani, 5 ogrenci ve 4 ders
static void loadSampleData(Department &dept) {
  // 1. Ogretim Elemanlari (2 kisi)
  Instructor *inst1 =
      new Instructor(1, "Yunus Sabri Kirca", "yskirca", "1234", "Dr.");
  Instructor *inst2 =
      new Instructor(2, "Ahmet Telceken", "atelceken", "1234", "Dr.");
  dept.addUser(inst1);
  dept.addUser(inst2);

  // 2. Ogrenciler (5 kisi)
  Student *s1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
  Student *s2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);
  Student *s3 = new Student(1003, "Neva Duman", "nduman", "12345",
                            10); // Kredi siniri testi icin dusuk
  Student *s4 = new Student(1004, "Begum Saglam", "bsaglam", "12345", 30);
  Student *s5 = new Student(1005, "Toprak Oguz", "toguz", "12345", 30);
  dept.addUser(s1);
  dept.addUser(s2);
  dept.addUser(s3);
  dept.addUser(s4);
  dept.addUser(s5);

  // 3. Dersler (4 ders)
  // Ders 101: LetterGrading, Finalized (PDF'deki ornek not hesabi ile ayni)
  Course c101(101, "Nesne Tabanli Programlama I", 4, 3, inst1,
              new LetterGrading());
  c101.addAssessment(new Exam("Vize", 30.0, 0.0));
  c101.addAssessment(new Homework("Odev", 20.0, 10.0));
  c101.addAssessment(new Exam("Final", 50.0, 40.0));
  dept.addCourse(c101);

  // Ders 102: LetterGrading, Grading (Project bonuslu not girisi icin)
  Course c102(102, "Veri Yapilari", 4, 4, inst1, new LetterGrading());
  c102.addAssessment(new Exam("Vize", 30.0, 0.0));
  c102.addAssessment(new Project("Proje", 30.0, 10.0));
  c102.addAssessment(new Exam("Final", 40.0, 35.0));
  dept.addCourse(c102);

  // Ders 103: PassFailGrading (YT/YZ), Finalized
  Course c103(103, "Muhendislik Etigi", 3, 5, inst2, new PassFailGrading());
  c103.addAssessment(new Homework("Odev", 30.0, 20.0));
  c103.addAssessment(new Project("Proje", 30.0, 5.0));
  c103.addAssessment(new Exam("Final", 40.0, 40.0));
  dept.addCourse(c103);

  // Ders 104: LetterGrading, Open (%80 agirlik - yeni degerlendirme ve kayit
  // testleri icin acik)
  Course c104(104, "Yazilim Muhendisligi", 5, 2, inst2, new LetterGrading());
  c104.addAssessment(new Exam("Vize", 25.0, 0.0));
  c104.addAssessment(new Homework("Odev", 25.0, 10.0));
  c104.addAssessment(new Project("Proje", 30.0, 10.0));
  dept.addCourse(c104);

  // 4. Ornek Kayitlar ve Notlar
  // 101 kayitlari (3/3 dolu -> kesinlesmis)
  dept.enroll(s1, 101);
  dept.enroll(s2, 101);
  dept.enroll(s4, 101);
  Course *course101 = dept.findCourse(101);
  course101->startGrading();
  // Ali: 70, 8, 60 -> 21 + 16 + 30 = 67.00 (DC)
  course101->enterScore(1001, 0, 70.0);
  course101->enterScore(1001, 1, 8.0);
  course101->enterScore(1001, 2, 60.0);
  // Ayse: 85, 10, 35 -> 25.5 + 20 + 17.5 = 63.00 ama Final < 40 oldugu icin FF
  course101->enterScore(1002, 0, 85.0);
  course101->enterScore(1002, 1, 10.0);
  course101->enterScore(1002, 2, 35.0);
  // Begum: 92, 10, 95 -> 27.6 + 20 + 47.5 = 95.10 (AA)
  course101->enterScore(1004, 0, 92.0);
  course101->enterScore(1004, 1, 10.0);
  course101->enterScore(1004, 2, 95.0);
  course101->finalizeGrades();

  // 102 kayitlari (Grading durumunda)
  dept.enroll(s1, 102);
  dept.enroll(s3, 102);
  dept.enroll(s5, 102);
  Course *course102 = dept.findCourse(102);
  course102->startGrading();
  course102->enterScore(1001, 0, 80.0);
  course102->enterScore(1001, 1, 105.0); // Bonuslu proje notu
  course102->enterScore(1001, 2, 75.0);

  // 103 kayitlari (YT / YZ, kesinlesmis)
  dept.enroll(s3, 103);
  dept.enroll(s5, 103);
  Course *course103 = dept.findCourse(103);
  course103->startGrading();
  // Neva: 18/20, 80, 70 -> 27 + 24 + 28 = 79.00 (YT)
  course103->enterScore(1003, 0, 18.0);
  course103->enterScore(1003, 1, 80.0);
  course103->enterScore(1003, 2, 70.0);
  // Toprak: 15/20, 70, 30 -> 22.5 + 21 + 12 = 55.50 (YZ)
  course103->enterScore(1005, 0, 15.0);
  course103->enterScore(1005, 1, 70.0);
  course103->enterScore(1005, 2, 30.0);
  course103->finalizeGrades();

  // 104 kayitlari (Open durumunda, 1/2 dolu)
  dept.enroll(s4, 104);
}

int main() {
  Department dept("Bilgisayar Muhendisligi");

  try {
    loadSampleData(dept);
  } catch (const Error &e) {
    cout << "Baslangic verileri yuklenirken hata: " << e.getMsg() << endl;
    return 1;
  }

  cout << "========================================" << endl;
  cout << "  DERS KAYIT VE NOT SISTEMI" << endl;
  cout << "  Bolum: " << dept.getName() << endl;
  cout << "========================================" << endl;

  Menu mainMenu("Ana Menu", "Cikis");
  mainMenu.addOption("Giris yap");
  mainMenu.addOption("Dersleri listele");

  while (true) {
    int choice = mainMenu.showAndGetChoice();
    if (choice == mainMenu.getExitChoice() || choice == -1) {
      break;
    }

    try {
      switch (choice) {
      case 1: {
        string username = Menu::readString("Kullanici adini giriniz: ");
        string password = Menu::readString("Sifreyi giriniz: ");

        User *user = dept.login(username, password);
        string roleText =
            (user->getRole() == "Student") ? "Ogrenci" : "Ogretim Elemani";
        cout << "Hos geldiniz, " << user->getName() << " (" << roleText << ")"
             << endl;

        // Polimorfizm: kullanicinin turune gore ilgili menu calisir
        user->showMenu(dept);
        break;
      }
      case 2:
        dept.listCourses();
        break;
      default:
        cout << "Hata: Gecersiz secim." << endl;
        break;
      }
    } catch (const Error &e) {
      cout << "Hata: " << e.getMsg() << endl;
    }
  }

  cout << "Program sonlandirildi." << endl;
  return 0;
}
