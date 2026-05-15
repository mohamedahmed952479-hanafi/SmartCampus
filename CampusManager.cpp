#include "CampusManager.h"
#include <iostream>
#include <limits>

using namespace std;

// =============================================
// Constructor / Destructor
// =============================================

CampusManager::CampusManager() : fileManager("resources.txt", "users.txt") {}

CampusManager::~CampusManager() {
    saveAll();
    for (Resource* r : resources) delete r;
    for (User*     u : users)     delete u;
    for (Order*    o : orders)    delete o;
}

// =============================================
// Load / Save
// =============================================

void CampusManager::loadAll() {
    try {
        fileManager.loadResources(resources);
    } catch (FileNotFoundException& e) {
        cout << e.what() << " — starting with empty resources.\n";
    }

    try {
        fileManager.loadUsers(users);
    } catch (FileNotFoundException& e) {
        cout << e.what() << " — starting with empty users.\n";
    }
}

void CampusManager::saveAll() {
    try {
        fileManager.saveResources(resources);
        fileManager.saveUsers(users);
    } catch (FileWriteException& e) {
        cerr << e.what() << "\n";
    }
}

// =============================================
// Resource Management
// =============================================

void CampusManager::addResource(Resource* r) {
    resources.push_back(r);
}

Resource* CampusManager::findResourceById(int id) {
    for (Resource* r : resources)
        if (r->getId() == id) return r;
    return nullptr;
}

void CampusManager::showAllResources() {
    if (resources.empty()) {
        cout << "No resources available.\n";
        return;
    }
    for (Resource* r : resources) {
        r->display();
        cout << "-------------------\n";
    }
}

// =============================================
// User Management
// =============================================

void CampusManager::addUser(User* u) {
    users.push_back(u);
}

User* CampusManager::findUserById(int id) {
    for (User* u : users)
        if (u->getId() == id) return u;
    return nullptr;
}

void CampusManager::showAllUsers() {
    if (users.empty()) {
        cout << "No users registered.\n";
        return;
    }
    for (User* u : users) {
        cout << "[" << u->getRole() << "] " << u->getName()
             << " (ID: " << u->getId() << ")\n";
    }
}

// =============================================
// Order Management
// =============================================

void CampusManager::placeOrder(User* user, const string& deliveryType, PaymentGateway& pg) {
    Order* order = new Order(user, deliveryType);

    cout << "\nEnter resource IDs to add (0 to finish):\n";
    while (true) {
        int rid, qty;
        cout << "Resource ID: ";
        cin >> rid;
        if (rid == 0) break;

        Resource* r = findResourceById(rid);
        if (!r) {
            cout << "Resource not found.\n";
            continue;
        }

        cout << "Quantity: ";
        cin >> qty;

        if (qty > r->getStock()) {
            throw OutOfStockException(r->getName(), qty, r->getStock());
        }

        order->addItem(r, qty);
    }

    try {
        pg.processPayment(order->calculateTotal());
        order->processPayment();
        order->printBill();
        orders.push_back(order);
    } catch (InvalidCardException& e) {
        cout << e.what() << "\n";
        delete order;
    }
}

// =============================================
// Sub Menus
// =============================================

void CampusManager::menuResources() {
    int choice;
    cout << "\n--- Resource Menu ---\n";
    cout << "1. Show All Resources\n";
    cout << "2. Search by ID\n";
    cout << "3. Restock Resource\n";
    cout << "4. Add Lab Hardware\n";
    cout << "5. Add Cafeteria Perishable\n";
    cout << "6. Add Bookstore Media\n";
    cout << "0. Back\n";
    cout << "Choice: ";
    cin >> choice;

    if (choice == 1) {
        showAllResources();
    }
    else if (choice == 2) {
        int id;
        cout << "Enter Resource ID: ";
        cin >> id;
        Resource* r = findResourceById(id);
        if (r) r->display();
        else cout << "Resource not found.\n";
    }
    else if (choice == 3) {
        int id, qty;
        cout << "Enter Resource ID: ";
        cin >> id;
        Resource* r = findResourceById(id);
        if (!r) { cout << "Resource not found.\n"; return; }
        cout << "Restock amount: ";
        cin >> qty;
        if (qty <= 0) throw NegativeRestockException(r->getName());
        r->restock(qty);
        cout << "Restocked successfully.\n";
    }
    else if (choice == 4) {
        int id, stock, warranty;
        string name;
        double price;
        cout << "ID: "; cin >> id;
        cout << "Name: "; cin >> name;
        cout << "Price: "; cin >> price;
        cout << "Stock: "; cin >> stock;
        cout << "Warranty Years: "; cin >> warranty;
        addResource(new LabHardware(id, name, price, stock, warranty));
        cout << "Lab Hardware added!\n";
    }
    else if (choice == 5) {
        int id, stock;
        string name, expiry;
        double price;
        cout << "ID: "; cin >> id;
        cout << "Name: "; cin >> name;
        cout << "Price: "; cin >> price;
        cout << "Stock: "; cin >> stock;
        cout << "Expiry Date: "; cin >> expiry;
        addResource(new CafeteriaPerishable(id, name, price, stock, expiry));
        cout << "Cafeteria Perishable added!\n";
    }
    else if (choice == 6) {
        int id, stock;
        string name, author;
        double price;
        cout << "ID: "; cin >> id;
        cout << "Name: "; cin >> name;
        cout << "Price: "; cin >> price;
        cout << "Stock: "; cin >> stock;
        cout << "Author: "; cin >> author;
        addResource(new BookstoreMedia(id, name, price, stock, author));
        cout << "Bookstore Media added!\n";
    }
}

void CampusManager::menuUsers() {
    int choice;
    cout << "\n--- User Menu ---\n";
    cout << "1. Show All Users\n";
    cout << "2. Search by ID\n";
    cout << "3. Add Student\n";
    cout << "4. Add Staff\n";
    cout << "0. Back\n";
    cout << "Choice: ";
    cin >> choice;

    if (choice == 1) {
        showAllUsers();
    }
    else if (choice == 2) {
        int id;
        cout << "Enter User ID: ";
        cin >> id;
        User* u = findUserById(id);
        if (u) cout << "[" << u->getRole() << "] " << u->getName() << "\n";
        else cout << "User not found.\n";
    }
    else if (choice == 3) {
        string name; int id;
        cout << "Name: "; cin >> name;
        cout << "ID: "; cin >> id;
        addUser(new Student(name, id));
        cout << "Student added!\n";
    }
    else if (choice == 4) {
        string name; int id;
        cout << "Name: "; cin >> name;
        cout << "ID: "; cin >> id;
        addUser(new Staff(name, id));
        cout << "Staff added!\n";
    }
}

void CampusManager::menuOrders() {
    int uid;
    cout << "\nEnter your User ID: ";
    cin >> uid;

    User* user = findUserById(uid);
    if (!user) {
        cout << "User not found.\n";
        return;
    }

    cout << "Delivery type (Pickup / Delivery): ";
    string delivery;
    cin >> delivery;

    cout << "Payment method (Cash / Card): ";
    string method;
    cin >> method;

    PaymentGateway pg;
    if (method == "Card") {
        pg.setMethod(PaymentMethod::CARD);
        cout << "Enter card number: ";
        string card;
        cin >> card;
        try {
            pg.setCardNumber(card);
        } catch (InvalidCardException& e) {
            cout << e.what() << "\n";
            return;
        }
    }

    try {
        placeOrder(user, delivery, pg);
    } catch (OutOfStockException& e) {
        cout << e.what() << "\n";
    }
}

// =============================================
// Main Menu
// =============================================

void CampusManager::run() {
    loadAll();

    int choice;
    do {
        cout << "\n====== Smart Campus Ecosystem ======\n";
        cout << "1. Resources\n";
        cout << "2. Users\n";
        cout << "3. Place Order\n";
        cout << "4. Save & Exit\n";
        cout << "Choice: ";
        cin >> choice;

        try {
            if      (choice == 1) menuResources();
            else if (choice == 2) menuUsers();
            else if (choice == 3) menuOrders();
        }
        catch (exception& e) {
            cerr << "[Error] " << e.what() << "\n";
        }

    } while (choice != 4);

    saveAll();
    cout << "Goodbye!\n";
}
