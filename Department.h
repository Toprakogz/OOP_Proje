// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: Kullanicilari ve dersleri tutan, islemleri yuruten Department sinifi.

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include "Course.h"
#include "User.h"
#include <string>
#include <vector>
using namespace std;

class Student;

class Department {
private:
    string name;
    vector<User*> users;
    vector<Course> courses;

    // users pointer sahipligi nedeniyle kopyalama kapatilir
    Department(const Department& other);
    Department& operator=(const Department& other);

public:
    Department(const string& name);
    ~Department();

    string getName() const;
    const vector<Course>& getCourses() const;

    void addUser(User* user);
    void addCourse(const Course& course);

    // Temel metodlar
    User* login(const string& user, const string& pass);
    Course* findCourse(int courseID);
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

    // Listeleme yardimcilari
    void listCourses() const;
    void listCoursesByInstructor(int instructorID) const;
    void printStudentCourses(int studentID) const;
};

#endif
