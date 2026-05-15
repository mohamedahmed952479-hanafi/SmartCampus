#pragma once

#include <vector>
#include <string>
#include "Resource.h"
#include "LabHardware.h"
#include "CafeteriaPerishable.h"
#include "BookstoreMedia.h"
#include "User.h"
#include "Order.h"
#include "FileManager.h"
#include "PaymentGateway.h"
#include "Exceptions.h"

using namespace std;

class CampusManager {
private:
    vector<Resource*> resources;
    vector<User*>     users;
    vector<Order*>    orders;
    FileManager       fileManager;

public:
    CampusManager();
    ~CampusManager();

    // Startup
    void loadAll();
    void saveAll();

    // Resource Management
    void addResource(Resource* r);
    Resource* findResourceById(int id);
    void showAllResources();

    // User Management
    void addUser(User* u);
    User* findUserById(int id);
    void showAllUsers();

    // Order Management
    void placeOrder(User* user, const string& deliveryType, PaymentGateway& pg);

    // Main Menu
    void run();

private:
    void menuResources();
    void menuUsers();
    void menuOrders();
};
