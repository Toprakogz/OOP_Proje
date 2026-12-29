// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: Ders veren ogretim elemanini temsil eden Instructor sinifi.

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

class Course;

class Instructor : public User {
private:
    string title; // Akademik unvan (ornegin Dr.)

    // Ogretim elemaninin sadece kendi dersine erisebilmesi ve menu islemleri icin yardimci metodlar
    Course* selectOwnCourse(Department& dept) const;
    void addAssessmentMenu(Department& dept);
    void changePolicyMenu(Department& dept);
    void startGradingMenu(Department& dept);
    void enterScoreMenu(Department& dept);
    void finalizeGradesMenu(Department& dept);
    void showGradeListMenu(Department& dept) const;

public:
    Instructor(int userID, const string& name,
               const string& username, const string& password,
               const string& title);

    string getTitle() const;

    string getRole() const;
    void showMenu(Department& dept);
    void printProperties() const;
};

#endif
