# Easy Delivery Company

## Description
A C++ console program for a small delivery company. It manages customers, drivers and deliveries, and lets customers rate delivered orders.

## Objectives
- Register customers and drivers.
- Create standard and express deliveries and calculate their cost.
- Track whether each delivery is pending or delivered.
- Collect feedback and show the average rating.

## OOP Concepts Applied
| Concept | Where it is used |
|---|---|
| Classes and objects | `Person`, `Customer`, `Driver`, `Delivery`, `ExpressDelivery`, `Feedback`, `DeliveryCompany` |
| Encapsulation | Data is private or protected and accessed through methods |
| Constructors and destructors | Constructors initialize each object; base classes have virtual destructors |
| Inheritance | `Customer` and `Driver` inherit `Person`; `ExpressDelivery` inherits `Delivery` |
| Polymorphism | Virtual `display()`, `calculateCost()` and `getType()` |
| Function overloading | Two versions of `DeliveryCompany::addFeedback` |
| Access modifiers | `public`, `private` and `protected` |

## Project Structure
```
include/   Person.h, Delivery.h, Feedback.h, DeliveryCompany.h
src/       main.cpp, DeliveryCompany.cpp
README.md
```

## Compile and Run
Requires a C++14 compiler. Run these from the project folder.

```bash
g++ -std=c++14 -Iinclude src/*.cpp -o delivery
./delivery
```
On Windows, run `delivery.exe` (in PowerShell: `.\delivery.exe`).

## How to Use
1. Add a customer.
2. Create a delivery using the customer ID.
3. Mark the delivery as delivered.
4. Give feedback, then view the average rating.

## Prices
- Standard: $2 + $0.50 per km
- Express: standard price + $3

## Limitations
Data is kept in memory only and is lost when the program closes. Drivers are registered but not yet assigned to deliveries.
