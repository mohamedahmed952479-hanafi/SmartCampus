#ifndef PAYMENTGATEWAY_H
#define PAYMENTGATEWAY_H

#include <string>
#include <stdexcept>
#include "Exceptions.h"

// =============================================
// PaymentMethod Enum
// =============================================

enum class PaymentMethod {
    CASH,
    CARD
};

// =============================================
// PaymentGateway Class
// =============================================

class PaymentGateway {
private:
    PaymentMethod method;
    std::string cardNumber;      // فاضية لو cash

    // Private helper
    bool validateCardNumber(const std::string& number) const;

public:
    // Constructors
    PaymentGateway();                                        // Cash by default
    explicit PaymentGateway(PaymentMethod method);           // Cash or Card (card number later)
    PaymentGateway(PaymentMethod method, const std::string& cardNumber); // Card with number

    // Setters
    void setMethod(PaymentMethod method);
    void setCardNumber(const std::string& cardNumber);       // throws InvalidCardException

    // Getters
    PaymentMethod getMethod() const;
    std::string getCardNumber() const;
    std::string getMethodAsString() const;

    // Core Function
    bool processPayment(double amount);                      // throws InvalidCardException

    // Display
    void displayPaymentInfo() const;

    // Destructor
    ~PaymentGateway() = default;
};

#endif // PAYMENTGATEWAY_H
