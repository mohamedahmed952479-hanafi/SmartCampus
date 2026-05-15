cmake_minimum_required(VERSION 3.20)
project(smartCampus)

set(CMAKE_CXX_STANDARD 17)

add_executable(smartCampus
        main.cpp
        Resource.cpp
        User.cpp
        Order.cpp
        OrderItem.cpp
        InventoryManager.cpp
        BookstoreMedia.cpp
        CafeteriaPerishable.cpp
        LabHardware.cpp
        FileManager.cpp
        PaymentGateway.cpp
        CampusManager.cpp
)