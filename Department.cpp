// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: Department sinifi gerceklemesi.

#include "Department.h"
#include "Error.h"
#include "Instructor.h"
#include "Student.h"
#include "Utils.h"
#include <iomanip>
#include <iostream>
using namespace std;

Department::Department(const string& name) : name(name) {
    // findCourse() ile alinan Course* adresleri yeniden boyutlandirmada bozulmasin diye
    courses.reserve(32);
}

Department::~Department() {
    for (int i = 0; i < (int)users.size(); i++) {
        delete users[i];
    }
    users.clear();
}

string Department::getName() const {
    return name;
}

const vector<Course>& Department::getCourses() const {
    return courses;
}

void Department::addUser(User* user) {
    if (user == 0) {
        throw Error("Gecersiz kullanici eklenemez.");
    }
    if (findPtrByID(users, user->getID()) != 0) {
        throw Error("Bu ID ile kayitli bir kullanici zaten var.");
    }
    users.push_back(user);
}

void Department::addCourse(const Course& course) {
    if (findObjByID(courses, course.getID()) != 0) {
        throw Error("Bu ID ile kayitli bir ders zaten var.");
    }
    courses.push_back(course);
}

User* Department::login(const string& user, const string& pass) {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i] != 0 && users[i]->checkAccount(user, pass)) {
            return users[i];
        }
    }
    throw Error("Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) {
    // Utils.h icindeki template findObjByID fonksiyonunu kullanir
    Course* c = findObjByID(courses, courseID);
    if (c == 0) {
        throw Error("Verilen ID ile ders bulunamadi.");
    }
    return c;
}

void Department::enroll(Student* s, int courseID) {
    if (s == 0) {
        throw Error("Gecersiz ogrenci.");
    }

    Course* c = findCourse(courseID);

    // Once ders durumunu ve cift kaydi kontrol et
    if (c->getStatus() != Open) {
        throw Error("Bu derse su anda kayit yapilamaz (ders Acik degil).");
    }
    if (c->findEnrollment(s->getID()) != 0) {
        throw Error("Bu ogrenci zaten bu derse kayitli.");
    }

    // Kural 2: Ogrencinin toplam kredisi maxCredits degerini asamaz
    int currentCredits = totalCredits(s->getID());
    if (currentCredits + c->getCredits() > s->getMaxCredits()) {
        throw Error("Kredi siniri asiliyor! Kayit reddedildi.");
    }

    // Kapasite kontrolu Course::enroll icinde yapilir
    c->enroll(s);
}

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (int i = 0; i < (int)courses.size(); i++) {
        if (courses[i].findEnrollment(studentID) != 0) {
            total += courses[i].getCredits();
        }
    }
    return total;
}

void Department::listCourses() const {
    cout << "\n=== " << name << " - Ders Listesi ===" << endl;
    if (courses.empty()) {
        cout << "Henuz acilmis ders yok." << endl;
        return;
    }
    for (int i = 0; i < (int)courses.size(); i++) {
        courses[i].printProperties();
    }
}

void Department::listCoursesByInstructor(int instructorID) const {
    cout << "\n=== Derslerim ===" << endl;
    bool found = false;
    for (int i = 0; i < (int)courses.size(); i++) {
        Instructor* inst = courses[i].getInstructor();
        if (inst != 0 && inst->getID() == instructorID) {
            courses[i].printProperties();
            found = true;
        }
    }
    if (!found) {
        cout << "Size atanmis ders bulunmuyor." << endl;
    }
}

void Department::printStudentCourses(int studentID) const {
    cout << "\n=== Kayitli Derslerim ve Notlarim ===" << endl;
    bool found = false;
    for (int i = 0; i < (int)courses.size(); i++) {
        const Enrollment* e = courses[i].findEnrollment(studentID);
        if (e == 0) {
            continue;
        }
        found = true;
        cout << "\n" << courses[i].getID() << " " << courses[i].getName()
             << " (" << courses[i].getCredits() << " kredi) - "
             << statusToString(courses[i].getStatus()) << endl;

        const vector<Assessment*>& assessments = courses[i].getAssessments();
        const vector<double>& scores = e->getScores();
        cout << fixed << setprecision(2);
        for (int j = 0; j < (int)assessments.size(); j++) {
            double score = (j < (int)scores.size()) ? scores[j] : 0.0;
            cout << "  " << assessments[j]->getName()
                 << " (%" << assessments[j]->getWeight() << "): "
                 << score << " / " << assessments[j]->getMaxScore() << endl;
        }
        if (courses[i].getStatus() == Finalized) {
            cout << "  Ortalama: " << e->getAverage()
                 << " | Harf Notu: " << e->getLetterGrade() << endl;
        } else {
            cout << "  Ortalama/Harf: Henuz kesinlesmedi." << endl;
        }
    }
    if (!found) {
        cout << "Kayitli oldugunuz ders bulunmuyor." << endl;
    }
}
