#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

// =============================================
// Constructor
// =============================================

FileManager::FileManager(string resourcesFile, string usersFile)
    : resourcesFile(resourcesFile), usersFile(usersFile) {}

// =============================================
// Save Resources
// Format per line:
//   LAB|id|name|price|stock|warrantyYears
//   CAF|id|name|price|stock|expiryDate
//   BOOK|id|name|price|stock|author
// =============================================

void FileManager::saveResources(const vector<Resource*>& resources) {
    ofstream file(resourcesFile);

    if (!file.is_open())
        throw FileWriteException(resourcesFile);

    for (Resource* r : resources) {
        // Try to detect the subtype by attempting dynamic_cast
        if (LabHardware* lh = dynamic_cast<LabHardware*>(r)) {
            file << "LAB|" << lh->getId() << "|" << lh->getName() << "|"
                 << lh->getPrice() << "|" << lh->getStock() << "|"
                 << lh->getWarrantyYears() << "\n";
        }
        else if (CafeteriaPerishable* cp = dynamic_cast<CafeteriaPerishable*>(r)) {
            file << "CAF|" << cp->getId() << "|" << cp->getName() << "|"
                 << cp->getPrice() << "|" << cp->getStock() << "|"
                 << cp->getExpiryDate() << "\n";
        }
        else if (BookstoreMedia* bm = dynamic_cast<BookstoreMedia*>(r)) {
            file << "BOOK|" << bm->getId() << "|" << bm->getName() << "|"
                 << bm->getPrice() << "|" << bm->getStock() << "|"
                 << bm->getAuthor() << "\n";
        }
        else {
            // Base Resource fallback
            file << "RES|" << r->getId() << "|" << r->getName() << "|"
                 << r->getPrice() << "|" << r->getStock() << "\n";
        }
    }

    file.close();
    cout << "[FileManager] Resources saved to " << resourcesFile << "\n";
}

// =============================================
// Save Users
// Format per line:
//   STUDENT|name|id
//   STAFF|name|id
// =============================================

void FileManager::saveUsers(const vector<User*>& users) {
    ofstream file(usersFile);

    if (!file.is_open())
        throw FileWriteException(usersFile);

    for (User* u : users) {
        file << u->getRole() << "|" << u->getName() << "|" << u->getId() << "\n";
    }

    file.close();
    cout << "[FileManager] Users saved to " << usersFile << "\n";
}

// =============================================
// Load Resources
// =============================================

void FileManager::loadResources(vector<Resource*>& resources) {
    ifstream file(resourcesFile);

    if (!file.is_open())
        throw FileNotFoundException(resourcesFile);

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string type;
        getline(ss, type, '|');

        try {
            if (type == "LAB") {
                int id, stock, warranty;
                string name;
                double price;
                string sid, sprice, sstock, swarranty;

                getline(ss, sid, '|');
                getline(ss, name, '|');
                getline(ss, sprice, '|');
                getline(ss, sstock, '|');
                getline(ss, swarranty, '|');

                id       = stoi(sid);
                price    = stod(sprice);
                stock    = stoi(sstock);
                warranty = stoi(swarranty);

                resources.push_back(new LabHardware(id, name, price, stock, warranty));
            }
            else if (type == "CAF") {
                int id, stock;
                string name, expiry;
                double price;
                string sid, sprice, sstock;

                getline(ss, sid, '|');
                getline(ss, name, '|');
                getline(ss, sprice, '|');
                getline(ss, sstock, '|');
                getline(ss, expiry, '|');

                id    = stoi(sid);
                price = stod(sprice);
                stock = stoi(sstock);

                resources.push_back(new CafeteriaPerishable(id, name, price, stock, expiry));
            }
            else if (type == "BOOK") {
                int id, stock;
                string name, author;
                double price;
                string sid, sprice, sstock;

                getline(ss, sid, '|');
                getline(ss, name, '|');
                getline(ss, sprice, '|');
                getline(ss, sstock, '|');
                getline(ss, author, '|');

                id    = stoi(sid);
                price = stod(sprice);
                stock = stoi(sstock);

                resources.push_back(new BookstoreMedia(id, name, price, stock, author));
            }
        }
        catch (const exception& e) {
            cerr << "[FileManager] Error parsing line: " << line << "\n";
            cerr << "  Reason: " << e.what() << "\n";
        }
    }

    file.close();
    cout << "[FileManager] Resources loaded from " << resourcesFile << "\n";
}

// =============================================
// Load Users
// =============================================

void FileManager::loadUsers(vector<User*>& users) {
    ifstream file(usersFile);

    if (!file.is_open())
        throw FileNotFoundException(usersFile);

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string role, name, sid;

        getline(ss, role, '|');
        getline(ss, name, '|');
        getline(ss, sid,  '|');

        try {
            int id = stoi(sid);
            if (role == "Student")
                users.push_back(new Student(name, id));
            else if (role == "Staff")
                users.push_back(new Staff(name, id));
            else
                cerr << "[FileManager] Unknown role: " << role << "\n";
        }
        catch (const exception& e) {
            cerr << "[FileManager] Error parsing user line: " << line << "\n";
            cerr << "  Reason: " << e.what() << "\n";
        }
    }

    file.close();
    cout << "[FileManager] Users loaded from " << usersFile << "\n";
}
