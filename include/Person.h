#ifndef PERSON_H
#define PERSON_H
#include <iostream>
#include <string>

// Base class for everyone in the company
class Person {
protected:              // visible to child classes
    int id;
    std::string name;
    std::string phone;
public:
    Person(int id, const std::string& name, const std::string& phone)
        : id(id), name(name), phone(phone) {}
    virtual ~Person() {}        // virtual destructor for safe deletion

    int getId() const { return id; }
    std::string getName() const { return name; }

    virtual void display() const = 0;   // pure virtual function
};

class Customer : public Person {
private:
    std::string address;
public:
    Customer(int id, const std::string& name, const std::string& phone,
             const std::string& address)
        : Person(id, name, phone), address(address) {}
    ~Customer() override {}

    void display() const override {
        std::cout << "Customer #" << id << " | " << name << " | " << phone
                  << " | " << address << '\n';
    }
};

class Driver : public Person {
private:
    std::string vehicle;
public:
    Driver(int id, const std::string& name, const std::string& phone,
           const std::string& vehicle)
        : Person(id, name, phone), vehicle(vehicle) {}
    ~Driver() override {}

    void display() const override {
        std::cout << "Driver #" << id << " | " << name << " | " << phone
                  << " | " << vehicle << '\n';
    }
};
#endif
