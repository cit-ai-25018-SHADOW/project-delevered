#include "DeliveryCompany.h"
#include <iostream>

Delivery* DeliveryCompany::findDelivery(int id) const {
    for (const auto& d : deliveries)
        if (d->getId() == id) return d.get();
    return nullptr;
}

bool DeliveryCompany::customerExists(int id) const {
    for (const auto& p : people)
        if (p->getId() == id && dynamic_cast<Customer*>(p.get())) return true;
    return false;
}

int DeliveryCompany::addCustomer(const std::string& name, const std::string& phone,
                                 const std::string& address) {
    people.push_back(std::make_unique<Customer>(nextPersonId, name, phone, address));
    return nextPersonId++;
}

int DeliveryCompany::addDriver(const std::string& name, const std::string& phone,
                               const std::string& vehicle) {
    people.push_back(std::make_unique<Driver>(nextPersonId, name, phone, vehicle));
    return nextPersonId++;
}

// Returns the new delivery ID, or -1 if the data is wrong
int DeliveryCompany::addDelivery(int customerId, double distanceKm, bool express) {
    if (!customerExists(customerId) || distanceKm <= 0) return -1;
    if (express)
        deliveries.push_back(std::make_unique<ExpressDelivery>(nextDeliveryId, customerId, distanceKm));
    else
        deliveries.push_back(std::make_unique<Delivery>(nextDeliveryId, customerId, distanceKm));
    return nextDeliveryId++;
}

bool DeliveryCompany::completeDelivery(int deliveryId) {
    Delivery* d = findDelivery(deliveryId);
    if (!d || d->isDelivered()) return false;
    d->markDelivered();
    return true;
}

bool DeliveryCompany::addFeedback(int deliveryId, int rating) {
    return addFeedback(deliveryId, rating, "No comment");
}

// Only a delivered order can be rated, and only once
bool DeliveryCompany::addFeedback(int deliveryId, int rating, const std::string& comment) {
    Delivery* d = findDelivery(deliveryId);
    if (!d || !d->isDelivered() || rating < 1 || rating > 5) return false;
    for (const auto& f : feedbacks)
        if (f.getDeliveryId() == deliveryId) return false;
    feedbacks.emplace_back(deliveryId, rating, comment);
    return true;
}

void DeliveryCompany::showPeople() const {
    if (people.empty()) std::cout << "No customers or drivers yet.\n";
    for (const auto& p : people) p->display();      // polymorphism
}

void DeliveryCompany::showDeliveries() const {
    if (deliveries.empty()) std::cout << "No deliveries yet.\n";
    for (const auto& d : deliveries) d->display();  // polymorphism
}

void DeliveryCompany::showFeedback() const {
    if (feedbacks.empty()) {
        std::cout << "No feedback yet.\n";
        return;
    }
    int total = 0;
    for (const auto& f : feedbacks) {
        f.display();
        total += f.getRating();
    }
    std::cout << "Average rating: "
              << static_cast<double>(total) / feedbacks.size() << "/5\n";
}
