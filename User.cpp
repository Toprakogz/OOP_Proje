// Yazan: Neva Duman 152120241069
// Tarih: 20.12.2026
// Aciklama: User abstract sinifinin gerceklemesi.

#include "User.h"
using namespace std;

User::User(int userID, const string& name,
           const string& username, const string& password)
    : userID(userID), name(name), username(username), password(password) {}

int User::getID() const {
    return userID;
}

string User::getName() const {
    return name;
}

string User::getUsername() const {
    return username;
}

bool User::checkAccount(const string& user, const string& pass) const {
    return (username == user && password == pass);
}
