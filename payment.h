#ifndef PAYMENT_H
#define PAYMENT_H

#include <iostream>
#include <string>
#include <utility>

class Payment {
private:
    int id;
    int patientId;
    double amount;
    std::string method;
    bool paid;

public:
    Payment(int id = 0, int patientId = 0, double amount = 0.0,
            std::string method = "Cash", bool paid = false)
        : id(id), patientId(patientId), amount(amount),
          method(std::move(method)), paid(paid) {}

    int getId() const { return id; }
    int getPatientId() const { return patientId; }
    double getAmount() const { return amount; }
    std::string getMethod() const { return method; }
    bool isPaid() const { return paid; }

    void markPaid(const std::string& paymentMethod) {
        method = paymentMethod;
        paid = true;
    }

    void display() const {
        std::cout << "[Payment #" << id << "] Patient #" << patientId
                  << " | Amount: $" << amount
                  << " | Method: " << method
                  << " | Status: " << (paid ? "Paid" : "Pending") << '\n';
    }
};

#endif // PAYMENT_H