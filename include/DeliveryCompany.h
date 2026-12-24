#ifndef DELIVERY_COMPANY_H
#define DELIVERY_COMPANY_H
#include <memory>
#include <string>
#include <vector>
#include "Delivery.h"
#include "Feedback.h"
#include "Person.h"

// Manages all the data of the company
class DeliveryCompany {
private:
    std::vector<std::unique_ptr<Person>> people;
    std::vector<std::unique_ptr<Delivery>> deliveries;
    std::vector<Feedback> feedbacks;
    int nextPersonId = 1;
    int nextDeliveryId = 1;

    Delivery* findDelivery(int id) const;
    bool customerExists(int id) const;
public:
    int addCustomer(const std::string& name, const std::string& phone,
                    const std::string& address);
    int addDriver(const std::string& name, const std::string& phone,
                  const std::string& vehicle);
    int addDelivery(int customerId, double distanceKm, bool express);
    bool completeDelivery(int deliveryId);

    // Function overloading: rating only, or rating with a comment
    bool addFeedback(int deliveryId, int rating);
    bool addFeedback(int deliveryId, int rating, const std::string& comment);

    void showPeople() const;
    void showDeliveries() const;
    void showFeedback() const;
};
#endif
