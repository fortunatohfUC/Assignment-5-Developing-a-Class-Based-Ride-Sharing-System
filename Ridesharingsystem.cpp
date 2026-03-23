// RideSharingSystem.cpp
// Ride Sharing System — C++ Implementation
// Demonstrates Encapsulation, Inheritance, and Polymorphism

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <memory>

using namespace std;

// ============================================================
// Base Class: Ride (demonstrates Inheritance & Polymorphism)
// ============================================================
class Ride {
protected:
    int rideID;
    string pickupLocation;
    string dropoffLocation;
    double distance; // in miles
    double calculatedFare;

public:
    Ride(int id, const string& pickup, const string& dropoff, double dist)
        : rideID(id), pickupLocation(pickup), dropoffLocation(dropoff),
          distance(dist), calculatedFare(0.0) {}

    virtual ~Ride() {}

    // Virtual method — overridden by subclasses (polymorphism)
    virtual double fare() {
        calculatedFare = distance * 1.50; // base rate: $1.50/mile
        return calculatedFare;
    }

    // Virtual method — overridden by subclasses (polymorphism)
    virtual void rideDetails() const {
        cout << "  Ride ID       : " << rideID << endl;
        cout << "  Type          : Base Ride" << endl;
        cout << "  Pickup        : " << pickupLocation << endl;
        cout << "  Drop-off      : " << dropoffLocation << endl;
        cout << "  Distance      : " << fixed << setprecision(1) << distance << " miles" << endl;
        cout << "  Fare          : $" << fixed << setprecision(2) << calculatedFare << endl;
    }

    virtual string getRideType() const { return "Base Ride"; }
    int getRideID() const { return rideID; }
    double getDistance() const { return distance; }
    double getFare() const { return calculatedFare; }
};

// ============================================================
// Derived Class: StandardRide (inherits from Ride)
// ============================================================
class StandardRide : public Ride {
public:
    StandardRide(int id, const string& pickup, const string& dropoff, double dist)
        : Ride(id, pickup, dropoff, dist) {}

    // Overridden fare calculation (polymorphism)
    double fare() override {
        calculatedFare = distance * 2.00; // $2.00 per mile
        return calculatedFare;
    }

    void rideDetails() const override {
        cout << "  Ride ID       : " << rideID << endl;
        cout << "  Type          : Standard Ride" << endl;
        cout << "  Pickup        : " << pickupLocation << endl;
        cout << "  Drop-off      : " << dropoffLocation << endl;
        cout << "  Distance      : " << fixed << setprecision(1) << distance << " miles" << endl;
        cout << "  Fare          : $" << fixed << setprecision(2) << calculatedFare << endl;
    }

    string getRideType() const override { return "Standard Ride"; }
};

// ============================================================
// Derived Class: PremiumRide (inherits from Ride)
// ============================================================
class PremiumRide : public Ride {
public:
    PremiumRide(int id, const string& pickup, const string& dropoff, double dist)
        : Ride(id, pickup, dropoff, dist) {}

    // Overridden fare calculation — higher rate (polymorphism)
    double fare() override {
        calculatedFare = distance * 3.50 + 5.00; // $3.50/mile + $5 surcharge
        return calculatedFare;
    }

    void rideDetails() const override {
        cout << "  Ride ID       : " << rideID << endl;
        cout << "  Type          : Premium Ride" << endl;
        cout << "  Pickup        : " << pickupLocation << endl;
        cout << "  Drop-off      : " << dropoffLocation << endl;
        cout << "  Distance      : " << fixed << setprecision(1) << distance << " miles" << endl;
        cout << "  Fare          : $" << fixed << setprecision(2) << calculatedFare << endl;
        cout << "  (Includes $5.00 premium surcharge)" << endl;
    }

    string getRideType() const override { return "Premium Ride"; }
};

// ============================================================
// Derived Class: PoolRide (inherits from Ride — extra creativity)
// ============================================================
class PoolRide : public Ride {
    int poolSize; // number of riders sharing

public:
    PoolRide(int id, const string& pickup, const string& dropoff, double dist, int pool = 2)
        : Ride(id, pickup, dropoff, dist), poolSize(pool) {}

    double fare() override {
        calculatedFare = (distance * 1.75) / poolSize; // split among riders
        return calculatedFare;
    }

    void rideDetails() const override {
        cout << "  Ride ID       : " << rideID << endl;
        cout << "  Type          : Pool Ride (shared with " << poolSize << " riders)" << endl;
        cout << "  Pickup        : " << pickupLocation << endl;
        cout << "  Drop-off      : " << dropoffLocation << endl;
        cout << "  Distance      : " << fixed << setprecision(1) << distance << " miles" << endl;
        cout << "  Fare per rider: $" << fixed << setprecision(2) << calculatedFare << endl;
    }

    string getRideType() const override { return "Pool Ride"; }
};

// ============================================================
// Driver Class (demonstrates Encapsulation)
// ============================================================
class Driver {
private:
    // Private data members — encapsulation
    int driverID;
    string name;
    double rating;
    vector<shared_ptr<Ride>> assignedRides; // private list

public:
    Driver(int id, const string& driverName, double driverRating)
        : driverID(id), name(driverName), rating(driverRating) {}

    // Public interface to private data — encapsulation
    void addRide(shared_ptr<Ride> ride) {
        assignedRides.push_back(ride);
    }

    int getRideCount() const {
        return assignedRides.size();
    }

    double getTotalEarnings() const {
        double total = 0.0;
        for (const auto& ride : assignedRides) {
            total += ride->getFare();
        }
        return total;
    }

    void getDriverInfo() const {
        cout << "========================================" << endl;
        cout << "Driver Information" << endl;
        cout << "========================================" << endl;
        cout << "  Driver ID     : " << driverID << endl;
        cout << "  Name          : " << name << endl;
        cout << "  Rating        : " << fixed << setprecision(1) << rating << " / 5.0" << endl;
        cout << "  Rides Completed: " << assignedRides.size() << endl;
        cout << "  Total Earnings: $" << fixed << setprecision(2) << getTotalEarnings() << endl;
        cout << "----------------------------------------" << endl;
        cout << "  Assigned Rides:" << endl;
        for (const auto& ride : assignedRides) {
            cout << "    - Ride #" << ride->getRideID()
                 << " (" << ride->getRideType() << ")"
                 << " | $" << fixed << setprecision(2) << ride->getFare() << endl;
        }
        cout << "========================================" << endl;
    }
};

// ============================================================
// Rider Class (demonstrates Encapsulation)
// ============================================================
class Rider {
private:
    int riderID;
    string name;
    vector<shared_ptr<Ride>> requestedRides; // private list

public:
    Rider(int id, const string& riderName)
        : riderID(id), name(riderName) {}

    void requestRide(shared_ptr<Ride> ride) {
        requestedRides.push_back(ride);
    }

    void viewRides() const {
        cout << "========================================" << endl;
        cout << "Rider: " << name << " (ID: " << riderID << ")" << endl;
        cout << "========================================" << endl;
        cout << "  Requested Rides:" << endl;
        if (requestedRides.empty()) {
            cout << "    (No rides requested)" << endl;
        } else {
            for (const auto& ride : requestedRides) {
                cout << endl;
                ride->rideDetails();
            }
        }
        cout << "========================================" << endl;
    }
};

// ============================================================
// Main — System Demonstration
// ============================================================
int main() {
    cout << "================================================" << endl;
    cout << "     RIDE SHARING SYSTEM — C++ Implementation   " << endl;
    cout << "================================================" << endl << endl;

    // --- Create rides of different types ---
    auto ride1 = make_shared<StandardRide>(101, "Downtown", "Airport", 12.5);
    auto ride2 = make_shared<PremiumRide>(102, "Hotel Grand", "Convention Center", 5.0);
    auto ride3 = make_shared<StandardRide>(103, "University", "Shopping Mall", 8.5);
    auto ride4 = make_shared<PremiumRide>(104, "Suburb North", "City Center", 15.0);
    auto ride5 = make_shared<PoolRide>(105, "Library", "Train Station", 6.0, 3);

    // --- Calculate fares (must be called before display) ---
    ride1->fare();
    ride2->fare();
    ride3->fare();
    ride4->fare();
    ride5->fare();

    // =======================================================
    // Demonstrate POLYMORPHISM: different ride types in one list
    // =======================================================
    cout << "--- Polymorphic Fare Calculation ---" << endl;
    cout << "Storing all rides in a single vector<Ride*> and" << endl;
    cout << "calling fare() and rideDetails() polymorphically:" << endl;
    cout << endl;

    vector<shared_ptr<Ride>> allRides = { ride1, ride2, ride3, ride4, ride5 };

    for (auto& ride : allRides) {
        ride->fare();         // polymorphic call
        ride->rideDetails();  // polymorphic call
        cout << endl;
    }

    // =======================================================
    // Demonstrate ENCAPSULATION: Driver with private rides list
    // =======================================================
    cout << endl;
    Driver driver1(201, "Alice Johnson", 4.5);
    driver1.addRide(ride1);
    driver1.addRide(ride2);
    driver1.addRide(ride5);
    driver1.getDriverInfo();

    Driver driver2(202, "Bob Martinez", 4.5);
    driver2.addRide(ride3);
    driver2.addRide(ride4);
    driver2.getDriverInfo();

    // =======================================================
    // Demonstrate ENCAPSULATION: Rider with private rides list
    // =======================================================
    cout << endl;
    Rider rider1(301, "Charlie Davis");
    rider1.requestRide(ride1);
    rider1.requestRide(ride4);
    rider1.viewRides();

    Rider rider2(302, "Dana Lee");
    rider2.requestRide(ride2);
    rider2.requestRide(ride3);
    rider2.requestRide(ride5);
    rider2.viewRides();

    cout << endl;
    cout << "================================================" << endl;
    cout << "  System demonstration complete." << endl;
    cout << "================================================" << endl;

    return 0;
}
