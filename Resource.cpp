
#include "Resource.h"
int Resource::totalResources = 0;

Resource::Resource() {
    id = 0; name = ""; price = 0; stock = 0;
}

Resource::Resource(int id, string name, double price, int stock) {
    this->id = id;
    this->name = name;
    this->price = price;
    this->stock = stock;
    totalResources++;
}

Resource::~Resource() {}

void Resource::display() const {
    cout << "ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Price: " << price << endl;
    cout << "Stock: " << stock << endl;
}

void Resource::restock(int quantity) { stock += quantity; }

bool Resource::purchase(int quantity) {
    if (quantity > stock) return false;
    stock -= quantity;
    return true;
}

int Resource::getId() const { return id; }
int Resource::getTotalResources() { return totalResources; }

bool Resource::operator>(const Resource& other) { return price > other.price; }

void compareCost(Resource& r1, Resource& r2) {
    if (r1 > r2) cout << r1.getName() << " is more expensive\n";
    else cout << r2.getName() << " is more expensive\n";
}
