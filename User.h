
#pragma once
#include <string>
using namespace std;

class User {
protected:
    string name;
    int id;

public:
    User(string name, int id);
    virtual string getRole() = 0;
    string getName();
    int getId() const { return id; }
    virtual ~User() = default;
};

class Student : public User {
public:
    Student(string name, int id);
    string getRole() override;
};

class Staff : public User {
public:
    Staff(string name, int id);
    string getRole() override;
};
