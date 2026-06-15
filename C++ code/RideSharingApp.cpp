#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Ride
{
protected:
    int rideID;
    string pickupLocation;
    string dropoffLocation;
    double distance;
    double fare;

public:
    Ride(int id, string pickup, string dropoff, double dist)
    {
        rideID = id;
        pickupLocation = pickup;
        dropoffLocation = dropoff;
        distance = dist;
        fare = 0;
    }

    virtual double calculateFare()
    {
        fare = distance * 2;
        return fare;
    }

    virtual void rideDetails()
    {
        cout << "Ride ID: " << rideID << endl;
        cout << "Pickup Location: " << pickupLocation << endl;
        cout << "Dropoff Location: " << dropoffLocation << endl;
        cout << "Distance: " << distance << " miles" << endl;
        cout << "Fare: $" << fixed << setprecision(2)
            << calculateFare() << endl;
    }

    virtual ~Ride()
    {
    }
};


class StandardRide : public Ride
{
public:
    StandardRide(int id, string pickup, string dropoff, double dist)
        : Ride(id, pickup, dropoff, dist)
    {
    }

    double calculateFare() override
    {
        fare = distance * 2;
        return fare;
    }
};


class PremiumRide : public Ride
{
public:
    PremiumRide(int id, string pickup, string dropoff, double dist)
        : Ride(id, pickup, dropoff, dist)
    {
    }

    double calculateFare() override
    {
        fare = distance * 4;
        return fare;
    }
};


class Driver
{
private:
    int driverID;
    string driverName;
    double rating;
    vector<Ride*> assignedRides;

public:
    Driver(int id, string name, double driverRating)
    {
        driverID = id;
        driverName = name;
        rating = driverRating;
    }

    void addRide(Ride* ride)
    {
        if (ride != nullptr)
        {
            assignedRides.push_back(ride);
        }
    }

    void getDriverInfo()
    {
        cout << "\nDriver Information" << endl;
        cout << "Driver ID: " << driverID << endl;
        cout << "Driver Name: " << driverName << endl;
        cout << "Rating: " << rating << endl;
        cout << "Number of Assigned Rides: "
            << assignedRides.size() << endl;
    }
};


class Rider
{
private:
    int riderID;
    string riderName;
    vector<Ride*> requestedRides;

public:
    Rider(int id, string name)
    {
        riderID = id;
        riderName = name;
    }

    void requestRide(Ride* ride)
    {
        if (ride != nullptr)
        {
            requestedRides.push_back(ride);
        }
    }

    void viewRides()
    {
        cout << "\nRider Information" << endl;
        cout << "Rider ID: " << riderID << endl;
        cout << "Rider Name: " << riderName << endl;

        cout << "\nRequested Ride History" << endl;

        if (requestedRides.empty())
        {
            cout << "No rides have been requested." << endl;
            return;
        }

        for (Ride* ride : requestedRides)
        {
            ride->rideDetails();
        }
    }
};


int main()
{
    StandardRide standardRide(
        101,
        "Airport",
        "Hotel",
        10
    );

    PremiumRide premiumRide(
        102,
        "Shopping Mall",
        "Downtown",
        15
    );

    Driver driver(
        1,
        "Donald Trumph",
        4.9
    );

    Rider rider(
        201,
        "Obama"
    );

    rider.requestRide(&standardRide);
    rider.requestRide(&premiumRide);

    driver.addRide(&standardRide);
    driver.addRide(&premiumRide);

    vector<Ride*> rideList;

    rideList.push_back(&standardRide);
    rideList.push_back(&premiumRide);

    cout << "Ride Sharing Application" << endl;

    cout << "\nAvailable Ride Details" << endl;

    for (Ride* currentRide : rideList)
    {
        currentRide->rideDetails();
    }

    driver.getDriverInfo();
    rider.viewRides();

    return 0;
}