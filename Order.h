#pragma once
#include <vector>
#include "OrderItem.h"
#include "User.h"
using namespace std;

class Order {
private:
    User* user;
    vector<OrderItem> items;
    string deliveryType;

public:
    Order(User* u, string type);
    void addItem(Resource* r, int quantity);
    bool processPayment();
    double calculateTotal();
    void printBill();
};
