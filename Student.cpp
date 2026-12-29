// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: Student sinifi ve ogrenci menusu gerceklemesi.

#include "Student.h"
#include "Course.h"
#include "Department.h"
#include "Error.h"
#include "Menu.h"
#include <iostream>
using namespace std;

Student::Student(int userID, const string& name,
                 const string& username, const string& password,
                 int maxCredits)
    : User(userID, name, username, password), maxCredits(maxCredits) {
    if (maxCredits <= 0) {
        throw Error("Maksimum kredi 0'dan buyuk olmalidir.");
    }
}

int Student::getMaxCredits() const {
    return maxCredits;
}

string Student::getRole() const {
    return "Student";
}

void Student::printProperties() const {
    cout << "No: " << getID()
         << " | Ad Soyad: " << getName()
         << " | Rol: Ogrenci"
         << " | Maks. Kredi: " << maxCredits << endl;
}

void Student::enrollCourse(Department& dept) {
    dept.listCourses();
    int courseID = Menu::readInt("Ders kimligi: ");
    dept.enroll(this, courseID);
    Course* c = dept.findCourse(courseID);
    cout << c->getID() << " " << c->getName()
         << " (" << c->getCredits() << " kredi) dersine kaydoldunuz." << endl;
    cout << "Toplam kredi: " << dept.totalCredits(getID())
         << "/" << maxCredits << endl;
}

void Student::dropCourse(Department& dept) {
    int courseID = Menu::readInt("Birakilacak ders kimligi: ");
    Course* c = dept.findCourse(courseID);
    c->drop(getID());
    cout << c->getID() << " " << c->getName()
         << " dersinden ayrildiniz." << endl;
    cout << "Toplam kredi: " << dept.totalCredits(getID())
         << "/" << maxCredits << endl;
}

void Student::showMyGrades(Department& dept) const {
    dept.printStudentCourses(getID());
    cout << "Toplam kredi: " << dept.totalCredits(getID())
         << "/" << maxCredits << endl;
}

void Student::showMenu(Department& dept) {
    Menu menu("Ogrenci Menusu (" + getName() + ")", "Oturumu kapat");
    menu.addOption("Dersleri listele");
    menu.addOption("Derse kaydol");
    menu.addOption("Dersi birak");
    menu.addOption("Derslerimi ve notlarimi goster");

    while (true) {
        int choice = menu.showAndGetChoice();
        if (choice == menu.getExitChoice() || choice == -1) {
            break;
        }

        try {
            switch (choice) {
                case 1:
                    dept.listCourses();
                    break;
                case 2:
                    enrollCourse(dept);
                    break;
                case 3:
                    dropCourse(dept);
                    break;
                case 4:
                    showMyGrades(dept);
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
