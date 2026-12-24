#ifndef DELIVERY_H
#define DELIVERY_H
#include <iostream>
#include <string>

// A normal delivery
class Delivery {
protected:
    int id;
    int customerId;
    double distanceKm;
    bool delivered;
public:
    Delivery(int id, int customerId, double distanceKm)
        : id(id), customerId(customerId), distanceKm(distanceKm), delivered(false) {}
    virtual ~Delivery() {}

    int getId() const { return id; }
    int getCustomerId() const { return customerId; }
    bool isDelivered() const { return delivered; }
    void markDelivered() { delivered = true; }

    virtual double calculateCost() const { return 2.0 + 0.5 * distanceKm; }
    virtual std::string getType() const { return "Standard"; }

    void display() const {
        std::cout << "Delivery #" << id << " | Customer #" << customerId
                  << " | " << getType() << " | " << distanceKm << " km | $"
                  << calculateCost() << " | "
                  << (delivered ? "Delivered" : "Pending") << '\n';
    }
};

// A faster delivery with an extra fee
class ExpressDelivery : public Delivery {
public:
    ExpressDelivery(int id, int customerId, double distanceKm)
        : Delivery(id, customerId, distanceKm) {}
    ~ExpressDelivery() override {}

    double calculateCost() const override { return Delivery::calculateCost() + 3.0; }
    std::string getType() const override { return "Express"; }
};
#endif
