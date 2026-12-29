// Yazan: Toprak Oğuz 152120241045
// Tarih: 20.12.2026
// Aciklama: Kural disi durumlarda firlatilacak basit Error sinifi (ders notu ornegine uygun).

#ifndef ERROR_H
#define ERROR_H

#include <string>
using namespace std;

class Error {
private:
    string message;

public:
    Error(const string& msg) : message(msg) {}

    string getMsg() const {
        return message;
    }
};

#endif
