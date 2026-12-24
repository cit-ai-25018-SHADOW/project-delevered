#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include "DeliveryCompany.h"

// Reads one line of text (exits cleanly if input ends)
std::string readText(const std::string& prompt) {
    std::string value;
    do {
        std::cout << prompt;
        if (!std::getline(std::cin, value)) std::exit(0);
    } while (value.empty());
    return value;
}

// Reads a number and repeats until the input is valid
double readNumber(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number.\n";
    }
}

// Reads a whole number; returns -1 if it has a fraction or is out of range
int readInt(const std::string& prompt) {
    double v = readNumber(prompt);
    if (v < 0 || v > 1000000 || v != static_cast<int>(v)) return -1;
    return static_cast<int>(v);
}

int main() {
    DeliveryCompany company;
    int choice;

    do {
        std::cout << "\n===== Easy Delivery Company =====\n"
                  << "1. Add customer\n2. Add driver\n3. Create delivery\n"
                  << "4. Mark delivery as delivered\n5. Give feedback\n"
                  << "6. Show customers and drivers\n7. Show deliveries\n"
                  << "8. Show feedback and average rating\n0. Exit\n";
        choice = readInt("Choice: ");

        if (choice == 1 || choice == 2) {
            std::string name = readText("Name: ");
            std::string phone = readText("Phone: ");
            int id = choice == 1
                ? company.addCustomer(name, phone, readText("Address: "))
                : company.addDriver(name, phone, readText("Vehicle: "));
            std::cout << "Added with ID " << id << '\n';
        } else if (choice == 3) {
            int customerId = readInt("Customer ID: ");
            double km = readNumber("Distance (km): ");
            bool express = readInt("Express? (1 = yes, 0 = no): ") == 1;
            int id = company.addDelivery(customerId, km, express);
            if (id == -1) std::cout << "Wrong customer ID or distance.\n";
            else std::cout << "Delivery created with ID " << id << '\n';
        } else if (choice == 4) {
            bool ok = company.completeDelivery(readInt("Delivery ID: "));
            std::cout << (ok ? "Marked as delivered.\n" : "Not found or already delivered.\n");
        } else if (choice == 5) {
            int id = readInt("Delivery ID: ");
            int rating = readInt("Rating (1-5): ");
            std::string comment;
            std::cout << "Comment (press Enter to skip): ";
            std::getline(std::cin, comment);
            bool ok = comment.empty() ? company.addFeedback(id, rating)
                                      : company.addFeedback(id, rating, comment);
            std::cout << (ok ? "Thank you for your feedback!\n"
                             : "Rejected: the order must be delivered, not yet rated, rating 1-5.\n");
        } else if (choice == 6) {
            company.showPeople();
        } else if (choice == 7) {
            company.showDeliveries();
        } else if (choice == 8) {
            company.showFeedback();
        } else if (choice != 0) {
            std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    std::cout << "Goodbye!\n";
    return 0;
}
