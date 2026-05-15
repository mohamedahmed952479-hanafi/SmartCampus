#pragma once
#include "Resource.h"

class LabHardware : public Resource {

private:
    int warrantyYears;

public:
    LabHardware(
        int id,
        string name,
        double price,
        int stock,
        int warrantyYears
    );

    void display() const override;
    int getWarrantyYears() const { return warrantyYears; }
};
