#include "BookstoreMedia.h"

BookstoreMedia::BookstoreMedia(
    int id,
    string name,
    double price,
    int stock,
    string author

) : Resource(id, name, price, stock) {

    this->author = author;
}

void BookstoreMedia::display() const {

    Resource::display();

    cout << "Author: "
        << author
        << endl;
}