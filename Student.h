// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: Derslere kaydolan ogrenci kullanicisini temsil eden Student sinifi.

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
    int maxCredits; // Donem icinde alabilecegi en yuksek kredi

    // Menu secenekleri icin yardimci metodlar
    void enrollCourse(Department& dept);
    void dropCourse(Department& dept);
    void showMyGrades(Department& dept) const;

public:
    Student(int userID, const string& name,
            const string& username, const string& password,
            int maxCredits = 30);

    int getMaxCredits() const;

    string getRole() const;
    void showMenu(Department& dept);
    void printProperties() const;
};

#endif
