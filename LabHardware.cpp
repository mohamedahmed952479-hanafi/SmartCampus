#include "LabHardware.h"

LabHardware::LabHardware(
    int id,
    string name,
    double price,
    int stock,
    int warrantyYears

) : Resource(id, name, price, stock) {

    this->warrantyYears = warrantyYears;
}

void LabHardware::display() const {

    Resource::display();

    cout << "Warranty: "
        << warrantyYears
        << " years\n";
}