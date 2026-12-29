// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: User, Student, Instructor, Department ve Utils template test programi.

#include "../src/Course.h"
#include "../src/Department.h"
#include "../src/Error.h"
#include "../src/Instructor.h"
#include "../src/LetterGrading.h"
#include "../src/Student.h"
#include "../src/Utils.h"
#include <cassert>
#include <iostream>

int main() {
    Department dept("Bilgisayar Muhendisligi");

    Instructor* inst = new Instructor(1, "Yunus Sabri Kırca", "yskirca", "1234", "Dr.");
    Student* s1 = new Student(1001, "Neva Duman", "nduman", "12345", 6);
    dept.addUser(inst);
    dept.addUser(s1);

    Course c1(101, "OOP I", 4, 2, inst, new LetterGrading());
    Course c2(102, "Veri Yapilari", 4, 2, inst, new LetterGrading());
    dept.addCourse(c1);
    dept.addCourse(c2);

    // Basarili giris ve rol testi
    User* logged = dept.login("nduman", "12345");
    assert(logged->getID() == 1001);
    assert(logged->getRole() == "Student");
    std::cout << "[PASS] Basarili giris ve rol testi\n";

    // Hatali sifre testi
    bool authFailed = false;
    try {
        dept.login("nduman", "yanlis");
    } catch (const Error&) {
        authFailed = true;
    }
    assert(authFailed);
    std::cout << "[PASS] Hatali sifre reddedildi\n";

    // Ilk ders kaydi (4/6 kredi)
    dept.enroll(s1, 101);
    assert(dept.totalCredits(1001) == 4);
    std::cout << "[PASS] Ilk ders kaydi ve totalCredits testi\n";

    // Kredi siniri asimi testi (4 + 4 > 6)
    bool creditFailed = false;
    try {
        dept.enroll(s1, 102);
    } catch (const Error&) {
        creditFailed = true;
    }
    assert(creditFailed);
    assert(dept.totalCredits(1001) == 4);
    std::cout << "[PASS] Kredi siniri asimi engellendi\n";

    // Bulunamayan ders testi
    bool notFound = false;
    try {
        dept.findCourse(999);
    } catch (const Error&) {
        notFound = true;
    }
    assert(notFound);
    std::cout << "[PASS] Gecersiz courseID hatasi yakalandi\n";

    // Template findPtrByID testi
    std::vector<User*> userList;
    userList.push_back(inst);
    userList.push_back(s1);
    assert(findPtrByID(userList, 1)->getRole() == "Instructor");
    assert(findPtrByID(userList, 999) == 0);
    std::cout << "[PASS] Template findPtrByID testi\n";

    std::cout << "Tum User/Department testleri basariyla gecti.\n";
    return 0;
}
