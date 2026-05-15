
#pragma once
#include "Resource.h"

class OrderItem {
public:
    Resource* resource;
    int quantity;

    OrderItem(Resource* r, int q);
    double getTotal();
};
