#include "Order.h"
#include <iostream>

Order::Order(User* u, string type) {
    user = u;
    deliveryType = type;
}

void Order::addItem(Resource* r, int quantity) {
    items.push_back(OrderItem(r, quantity));
}

bool Order::processPayment() {
    for (auto& item : items) {
        if (!item.resource->purchase(item.quantity)) {
            cout << "[Order] Not enough stock for: " << item.resource->getName() << "\n";
            return false;
        }
    }
    return true;
}

double Order::calculateTotal() {
    double total = 0;
    for (auto& item : items) {
        total += item.getTotal();
    }
    if (user->getRole() == "Staff")
        total *= 0.9;
    if (deliveryType == "Delivery")
        total += 20;
    return total;
}

void Order::printBill() {
    cout << "\n--- BILL ---\n";
    for (auto& item : items) {
        cout << item.resource->getName()
             << " x" << item.quantity
             << " = " << item.getTotal() << "\n";
    }
    cout << "Total = " << calculateTotal() << "\n";
}
