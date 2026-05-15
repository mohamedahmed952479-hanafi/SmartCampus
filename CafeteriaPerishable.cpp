#include "CafeteriaPerishable.h"

CafeteriaPerishable::CafeteriaPerishable(
    int id,
    string name,
    double price,
    int stock,
    string expiryDate

) : Resource(id, name, price, stock) {

    this->expiryDate = expiryDate;
}

void CafeteriaPerishable::display() const {

    Resource::display();

    cout << "Expiry Date: "
        << expiryDate
        << endl;
}