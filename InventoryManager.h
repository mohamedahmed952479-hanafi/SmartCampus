#pragma once

#include <vector>
#include "Resource.h"

class InventoryManager {

private:
    vector<Resource*> resources;

public:
    void addResource(Resource* resource);

    void showAll();

    Resource* searchById(int id);
};
