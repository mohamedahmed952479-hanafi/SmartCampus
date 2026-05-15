#include "PaymentGateway.h"
#include <iostream>
#include <algorithm>  // for all_of

// =============================================
// Private Helper: Validate Card Number
// =============================================

bool PaymentGateway::validateCardNumber(const std::string& number) const {
    // Rule 1: exactly 16 digits
    if (number.length() != 16) return false;

    // Rule 2: all characters must be numeric
    return std::all_of(number.begin(), number.end(), ::isdigit);
}

// =============================================
// Constructors
// =============================================

PaymentGateway::PaymentGateway()
    : method(PaymentMethod::CASH), cardNumber("") {}

PaymentGateway::PaymentGateway(PaymentMethod method)
    : method(method), cardNumber("") {}

PaymentGateway::PaymentGateway(PaymentMethod method, const std::string& cardNumber)
    : method(method), cardNumber("") {
    if (method == PaymentMethod::CARD) {
        setCardNumber(cardNumber); // validates inside
    }
}

// =============================================
// Setters
// =============================================

void PaymentGateway::setMethod(PaymentMethod method) {
    this->method = method;
}

void PaymentGateway::setCardNumber(const std::string& cardNumber) {
    if (!validateCardNumber(cardNumber)) {
        throw InvalidCardException(
            "Invalid card number: '" + cardNumber +
            "'. Card must be exactly 16 numeric digits."
        );
    }
    this->cardNumber = cardNumber;
}

// =============================================
// Getters
// =============================================

PaymentMethod PaymentGateway::getMethod() const {
    return method;
}

std::string PaymentGateway::getCardNumber() const {
    return cardNumber;
}

std::string PaymentGateway::getMethodAsString() const {
    return (method == PaymentMethod::CASH) ? "Cash" : "Card";
}

// =============================================
// Core: Process Payment
// =============================================

bool PaymentGateway::processPayment(double amount) {
    if (amount <= 0) {
        std::cerr << "[Payment] Error: Amount must be positive.\n";
        return false;
    }

    if (method == PaymentMethod::CASH) {
        std::cout << "[Payment] Processing CASH payment of $" << amount << " ...\n";
        std::cout << "[Payment] Cash payment successful!\n";
        return true;
    }

    // CARD payment
    if (cardNumber.empty()) {
        throw InvalidCardException(
            "No card number provided. Please set a valid 16-digit card number."
        );
    }

    // Card is already validated on set, but double check
    if (!validateCardNumber(cardNumber)) {
        throw InvalidCardException(
            "Stored card number is invalid. Please update your card."
        );
    }

    std::cout << "[Payment] Processing CARD payment of $" << amount << " ...\n";
    std::cout << "[Payment] Card ending in " << cardNumber.substr(12) << " charged successfully!\n";
    return true;
}

// =============================================
// Display
// =============================================

void PaymentGateway::displayPaymentInfo() const {
    std::cout << "====== Payment Info ======\n";
    std::cout << "Method : " << getMethodAsString() << "\n";
    if (method == PaymentMethod::CARD) {
        if (!cardNumber.empty()) {
            std::cout << "Card   : **** **** **** " << cardNumber.substr(12) << "\n";
        } else {
            std::cout << "Card   : Not set\n";
        }
    }
    std::cout << "==========================\n";
}
