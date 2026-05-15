#pragma once
#include "Resource.h"

class CafeteriaPerishable : public Resource {

private:
    string expiryDate;

public:
    CafeteriaPerishable(
        int id,
        string name,
        double price,
        int stock,
        string expiryDate
    );

    void display() const override;
    string getExpiryDate() const { return expiryDate; }
};
