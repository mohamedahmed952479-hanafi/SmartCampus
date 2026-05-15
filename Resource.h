
#pragma once
#include <iostream>
#include <string>
using namespace std;

class Resource {
protected:
    int id;
    string name;
    double price;
    int stock;
    static int totalResources;

public:
    Resource();
    Resource(int id, string name, double price, int stock);
    virtual ~Resource();

    virtual void display() const;

    void restock(int quantity);
    bool purchase(int quantity);

    int getId() const;
    static int getTotalResources();

    // ✅ REQUIRED GETTERS
    double getPrice() const { return price; }
    string getName() const { return name; }
    int getStock() const { return stock; }

    bool operator>(const Resource& other);
    friend void compareCost(Resource& r1, Resource& r2);
};
