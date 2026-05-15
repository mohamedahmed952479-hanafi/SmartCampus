#include "InventoryManager.h"

void InventoryManager::addResource(Resource* resource) {
    resources.push_back(resource);
}

void InventoryManager::showAll() {
    for (size_t i = 0; i < resources.size(); i++) {
        resources[i]->display();
        cout << "-------------------\n";
    }
}

Resource* InventoryManager::searchById(int id) {
    for (size_t i = 0; i < resources.size(); i++) {
        if (resources[i]->getId() == id)
            return resources[i];
    }
    return nullptr;
}