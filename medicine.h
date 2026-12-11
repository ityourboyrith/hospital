#ifndef MEDICINE_H
#define MEDICINE_H

#include <iostream>
#include <string>
#include <utility>

class Medicine {
private:
    int id;
    std::string name;
    double price;
    int stock;

public:
    Medicine(int id = 0, std::string name = "", double price = 0.0, int stock = 0)
        : id(id), name(std::move(name)), price(price), stock(stock) {}

    int getId() const { return id; }
    std::string getName() const { return name; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    bool dispense(int quantity) {
        if (quantity <= 0 || quantity > stock) {
            return false;
        }
        stock -= quantity;
        return true;
    }

    void restock(int quantity) {
        if (quantity > 0) {
            stock += quantity;
        }
    }

    void display() const {
        std::cout << "[Medicine #" << id << "] " << name
                  << " | Price: $" << price
                  << " | Stock: " << stock << '\n';
    }
};

#endif // MEDICINE_H