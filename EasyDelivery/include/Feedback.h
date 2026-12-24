#ifndef FEEDBACK_H
#define FEEDBACK_H
#include <iostream>
#include <string>

// A customer's rating of one delivery
class Feedback {
private:
    int deliveryId;
    int rating;             // 1 to 5
    std::string comment;
public:
    Feedback(int deliveryId, int rating, const std::string& comment)
        : deliveryId(deliveryId), rating(rating), comment(comment) {}
    ~Feedback() {}

    int getDeliveryId() const { return deliveryId; }
    int getRating() const { return rating; }

    void display() const {
        std::cout << "Delivery #" << deliveryId << " | " << rating << "/5 | "
                  << comment << '\n';
    }
};
#endif
