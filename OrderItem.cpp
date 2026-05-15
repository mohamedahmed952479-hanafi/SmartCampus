
#include "OrderItem.h"

OrderItem::OrderItem(Resource* r, int q) {
    resource = r;
    quantity = q;
}

double OrderItem::getTotal() {
    return resource->getPrice() * quantity;
}
