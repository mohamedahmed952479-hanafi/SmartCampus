#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// =============================================
// Payment Exceptions
// =============================================

class InvalidCardException : public std::runtime_error {
public:
    explicit InvalidCardException(const std::string& msg)
        : std::runtime_error("[Payment Error] " + msg) {}
};

class InvalidPaymentMethodException : public std::runtime_error {
public:
    explicit InvalidPaymentMethodException(const std::string& msg)
        : std::runtime_error("[Payment Error] " + msg) {}
};

// =============================================
// Stock / Inventory Exceptions
// =============================================

class OutOfStockException : public std::runtime_error {
public:
    explicit OutOfStockException(const std::string& itemName, int requested, int available)
        : std::runtime_error(
            "[Stock Error] Cannot purchase '" + itemName +
            "'. Requested: " + std::to_string(requested) +
            ", Available: " + std::to_string(available)
          ) {}
};

class NegativeRestockException : public std::runtime_error {
public:
    explicit NegativeRestockException(const std::string& itemName)
        : std::runtime_error(
            "[Stock Error] Restock amount for '" + itemName + "' must be positive."
          ) {}
};

// =============================================
// File I/O Exceptions
// =============================================

class FileNotFoundException : public std::runtime_error {
public:
    explicit FileNotFoundException(const std::string& filename)
        : std::runtime_error(
            "[File Error] File not found: '" + filename + "'"
          ) {}
};

class FileReadException : public std::runtime_error {
public:
    explicit FileReadException(const std::string& filename)
        : std::runtime_error(
            "[File Error] Failed to read file: '" + filename + "'"
          ) {}
};

class FileWriteException : public std::runtime_error {
public:
    explicit FileWriteException(const std::string& filename)
        : std::runtime_error(
            "[File Error] Failed to write to file: '" + filename + "'"
          ) {}
};

// =============================================
// User / Order Exceptions (للتعامل مع الشخص التاني)
// =============================================

class InvalidUserException : public std::runtime_error {
public:
    explicit InvalidUserException(const std::string& msg)
        : std::runtime_error("[User Error] " + msg) {}
};

class OrderNotFoundException : public std::runtime_error {
public:
    explicit OrderNotFoundException(int orderId)
        : std::runtime_error(
            "[Order Error] Order with ID " + std::to_string(orderId) + " not found."
          ) {}
};

#endif // EXCEPTIONS_H
