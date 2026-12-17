#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <functional>

using namespace std;

enum class Status { Pending, InTransit, Delivered, Cancelled };
enum class Quality { Unrated, Excellent, Good, Poor };

string statusText(Status s) {
    static const string names[] = {"Pending", "In Transit", "Delivered", "Cancelled"};
    return names[static_cast<int>(s)];
}

string qualityText(Quality q) {
    static const string names[] = {"Unrated", "Excellent", "Good", "Poor"};
    return names[static_cast<int>(q)];
}

class Order {
protected:
    int id;
    string customer, address, note;
    Status status;
    Quality quality;
    int score; // 1 - 5

public:
    Order(int id, string c, string a)
        : id(id), customer(c), address(a), note("None"),
          status(Status::Pending), quality(Quality::Unrated), score(0) {}

    virtual ~Order() = default;
    virtual string type() const = 0;

    int getId() const { return id; }
    Status getStatus() const { return status; }
    Quality getQuality() const { return quality; }
    int getScore() const { return score; }

    void setStatus(Status s) { status = s; }
    void rate(Quality q, int s, string n = "None") {
        quality = q;
        score = (s >= 1 && s <= 5) ? s : 0;
        note = n;
    }

    virtual void show() const {
        cout << "#" << id << " [" << type() << "] " << customer << " - " << address
             << " | " << statusText(status)
             << " | Q: " << qualityText(quality)
             << " | Rate: " << score << "/5"
             << " | Note: " << note << "\n";
    }
};

class StandardOrder : public Order {
public:
    StandardOrder(int id, string c, string a) : Order(id, c, a) {}
    string type() const override { return "Standard"; }
};

class ExpressOrder : public Order {
    double fee;
public:
    ExpressOrder(int id, string c, string a, double f) : Order(id, c, a), fee(f) {}
    string type() const override { return "Express"; }
    void show() const override {
        Order::show();
        cout << "   + Priority Fee: $" << fee << "\n";
    }
};

class DeliverySystem {
    vector<shared_ptr<Order>> orders;

    shared_ptr<Order> find(int id) {
        for (auto& o : orders)
            if (o->getId() == id) return o;
        return nullptr;
    }

public:
    void add(shared_ptr<Order> o) { orders.push_back(o); }

    void updateStatus(int id, Status s) {
        if (auto o = find(id)) o->setStatus(s);
    }

    void addFeedback(int id, Quality q, int score, string note = "None") {
        if (auto o = find(id)) o->rate(q, score, note);
    }

    void filter(const string& title, function<bool(const Order&)> cond) const {
        cout << "\n=== " << title << " ===\n";
        bool any = false;
        for (const auto& o : orders) {
            if (cond(*o)) { o->show(); any = true; }
        }
        if (!any) cout << "No results.\n";
    }

    void summary() const {
        int count[4] = {0}, rated = 0;
        double sum = 0;
        for (const auto& o : orders) {
            count[static_cast<int>(o->getStatus())]++;
            if (o->getScore() > 0) { sum += o->getScore(); rated++; }
        }
        cout << "\n=== Summary ===\n"
             << "Total: " << orders.size()
             << " | Pending: " << count[0]
             << " | In Transit: " << count[1]
             << " | Delivered: " << count[2]
             << " | Cancelled: " << count[3] << "\n"
             << "Avg Satisfaction: " << (rated ? to_string(sum / rated) : "N/A") << "\n";
    }
};

int main() {
    DeliverySystem sys;

    sys.add(make_shared<StandardOrder>(101, "Ali", "Baghdad"));
    sys.add(make_shared<ExpressOrder>(102, "Sara", "Ramadi", 5.0));
    sys.add(make_shared<StandardOrder>(103, "Omar", "Basra"));

    sys.updateStatus(101, Status::Delivered);
    sys.addFeedback(101, Quality::Excellent, 5, "Fast delivery");

    sys.updateStatus(102, Status::Delivered);
    sys.addFeedback(102, Quality::Poor, 2, "Damaged box");

    sys.updateStatus(103, Status::InTransit);

    sys.filter("All Orders", [](const Order&) { return true; });
    sys.filter("Low Ratings (<=3)", [](const Order& o) {
        return o.getScore() > 0 && o.getScore() <= 3;
    });
    sys.filter("Delivered", [](const Order& o) {
        return o.getStatus() == Status::Delivered;
    });

    sys.summary();
    return 0;
}
