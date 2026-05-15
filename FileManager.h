#pragma once

#include <string>
#include <vector>
#include "Resource.h"
#include "LabHardware.h"
#include "CafeteriaPerishable.h"
#include "BookstoreMedia.h"
#include "User.h"
#include "Exceptions.h"

using namespace std;

class FileManager {
private:
    string resourcesFile;
    string usersFile;

public:
    FileManager(string resourcesFile = "resources.txt",
                string usersFile    = "users.txt");

    // Save
    void saveResources(const vector<Resource*>& resources);
    void saveUsers(const vector<User*>& users);

    // Load
    void loadResources(vector<Resource*>& resources);
    void loadUsers(vector<User*>& users);
};
