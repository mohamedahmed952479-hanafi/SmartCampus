
#include "User.h"

User::User(string name, int id) {
    this->name = name;
    this->id = id;
}

string User::getName() {
    return name;
}

Student::Student(string name, int id) : User(name, id) {}
string Student::getRole() { return "Student"; }

Staff::Staff(string name, int id) : User(name, id) {}
string Staff::getRole() { return "Staff"; }
