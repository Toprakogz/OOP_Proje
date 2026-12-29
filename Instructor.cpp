// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: Instructor sinifi ve ogretim elemani menusu gerceklemesi.

#include "Instructor.h"
#include "Course.h"
#include "Department.h"
#include "Error.h"
#include "Exam.h"
#include "Homework.h"
#include "LetterGrading.h"
#include "Menu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include <iomanip>
#include <iostream>
using namespace std;

Instructor::Instructor(int userID, const string& name,
                       const string& username, const string& password,
                       const string& title)
    : User(userID, name, username, password), title(title) {}

string Instructor::getTitle() const {
    return title;
}

string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::printProperties() const {
    cout << "ID: " << getID()
         << " | " << title << " " << getName()
         << " | Rol: Ogretim Elemani" << endl;
}

Course* Instructor::selectOwnCourse(Department& dept) const {
    dept.listCoursesByInstructor(getID());
    int courseID = Menu::readInt("Islem yapilacak ders kimligi: ");
    Course* c = dept.findCourse(courseID);
    if (c->getInstructor() == 0 || c->getInstructor()->getID() != getID()) {
        throw Error("Yalnizca kendi dersleriniz uzerinde islem yapabilirsiniz.");
    }
    return c;
}

void Instructor::addAssessmentMenu(Department& dept) {
    Course* c = selectOwnCourse(dept);
    if (c->getStatus() != Open) {
        throw Error("Degerlendirme yalnizca ders Acik (Open) iken eklenebilir.");
    }

    cout << "Mevcut toplam agirlik: %" << fixed << setprecision(2)
         << c->getTotalWeight() << endl;
    cout << "Degerlendirme turu:\n1. Exam (Sinav)\n2. Homework (Odev)\n3. Project (Proje)" << endl;
    int type = Menu::readInt("Tur secimi: ");
    string aName = Menu::readLine("Degerlendirme adi: ");
    double weight = Menu::readDouble("Agirlik (%): ");

    if (weight <= 0.0 || weight > 100.0) {
        throw Error("Degerlendirme agirligi 0 ile 100 arasinda olmalidir (0 haric).");
    }
    if (c->getTotalWeight() + weight > 100.0 + 1e-6) {
        throw Error("Toplam degerlendirme agirligi 100'u asamaz.");
    }

    Assessment* a = 0;
    if (type == 1) {
        double minScore = Menu::readDouble("Asgari gecme notu (yoksa 0): ");
        a = new Exam(aName, weight, minScore);
    } else if (type == 2) {
        double maxScore = Menu::readDouble("En yuksek not (maxScore): ");
        a = new Homework(aName, weight, maxScore);
    } else if (type == 3) {
        double bonus = Menu::readDouble("Ek puan siniri (bonusLimit, yoksa 0): ");
        a = new Project(aName, weight, bonus);
    } else {
        throw Error("Gecersiz degerlendirme turu secildi.");
    }

    c->addAssessment(a);
    cout << aName << " eklendi. Yeni toplam agirlik: %"
         << fixed << setprecision(2) << c->getTotalWeight() << endl;
}

void Instructor::changePolicyMenu(Department& dept) {
    Course* c = selectOwnCourse(dept);
    if (c->getStatus() != Open) {
        throw Error("Politika yalnizca ders Acik (Open) iken degistirilebilir.");
    }

    cout << "Notlandirma politikasi:\n1. LetterGrading (AA-FF)\n2. PassFailGrading (YT-YZ)" << endl;
    int type = Menu::readInt("Secim: ");

    GradingPolicy* p = 0;
    if (type == 1) {
        p = new LetterGrading();
    } else if (type == 2) {
        p = new PassFailGrading();
    } else {
        throw Error("Gecersiz politika secimi.");
    }

    c->setPolicy(p);
    cout << "Politika guncellendi: " << p->getName() << endl;
}

void Instructor::startGradingMenu(Department& dept) {
    Course* c = selectOwnCourse(dept);
    c->startGrading();
    cout << c->getID() << " " << c->getName()
         << " dersi icin not girisi baslatildi." << endl;
}

void Instructor::enterScoreMenu(Department& dept) {
    Course* c = selectOwnCourse(dept);
    if (c->getStatus() != Grading) {
        throw Error("Notlar yalnizca ders Not Girisi (Grading) durumundayken girilebilir.");
    }

    const vector<Enrollment>& enrollments = c->getEnrollments();
    if (enrollments.empty()) {
        cout << "Bu derste kayitli ogrenci yok." << endl;
        return;
    }

    cout << "\nKayitli Ogrenciler:" << endl;
    for (int i = 0; i < (int)enrollments.size(); i++) {
        Student* s = enrollments[i].getStudent();
        cout << "  " << s->getID() << " - " << s->getName() << endl;
    }
    int studentID = Menu::readInt("Ogrenci No: ");

    const vector<Assessment*>& assessments = c->getAssessments();
    cout << "\nDegerlendirmeler:" << endl;
    for (int i = 0; i < (int)assessments.size(); i++) {
        cout << "  " << (i + 1) << ". " << assessments[i]->getName()
             << " (%" << fixed << setprecision(2) << assessments[i]->getWeight()
             << ", maks: " << assessments[i]->getMaxScore() << ")" << endl;
    }
    int number = Menu::readInt("Degerlendirme numarasi: ");
    double score = Menu::readDouble("Not: ");

    c->enterScore(studentID, number - 1, score);
    cout << "Not kaydedildi." << endl;
}

void Instructor::finalizeGradesMenu(Department& dept) {
    Course* c = selectOwnCourse(dept);
    c->finalizeGrades();
    cout << c->getID() << " " << c->getName()
         << " dersinin notlari kesinlestirildi." << endl;
    c->printGradeList();
}

void Instructor::showGradeListMenu(Department& dept) const {
    Course* c = selectOwnCourse(dept);
    c->printGradeList();
}

void Instructor::showMenu(Department& dept) {
    Menu menu("Ogretim Elemani Menusu (" + title + " " + getName() + ")", "Oturumu kapat");
    menu.addOption("Derslerimi goster");
    menu.addOption("Degerlendirme ekle");
    menu.addOption("Notlandirma politikasini degistir");
    menu.addOption("Not girisini baslat");
    menu.addOption("Not gir");
    menu.addOption("Notlari kesinlestir");
    menu.addOption("Not listesini goster");

    while (true) {
        int choice = menu.showAndGetChoice();
        if (choice == menu.getExitChoice() || choice == -1) {
            break;
        }

        try {
            switch (choice) {
                case 1:
                    dept.listCoursesByInstructor(getID());
                    break;
                case 2:
                    addAssessmentMenu(dept);
                    break;
                case 3:
                    changePolicyMenu(dept);
                    break;
                case 4:
                    startGradingMenu(dept);
                    break;
                case 5:
                    enterScoreMenu(dept);
                    break;
                case 6:
                    finalizeGradesMenu(dept);
                    break;
                case 7:
                    showGradeListMenu(dept);
                    break;
                default:
                    cout << "Hata: Gecersiz secim." << endl;
                    break;
            }
        } catch (const Error& e) {
            cout << "Hata: " << e.getMsg() << endl;
        }
    }
}
