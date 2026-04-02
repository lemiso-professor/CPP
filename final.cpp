#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>

using namespace std;

// Task 3: Global variable
string companyName = "Global Motors Ltd.";

// Task 1: Base Class Creation
class Vehicle {
protected:
    string brand;
    string model;

public:
    // Task 1: Static variable to track vehicle count
    static int count;

    // Task 1: Constructor to initialize data and update count
    Vehicle(string b, string m) : brand(b), model(m) {
        count++;
    }

    // Virtual destructor for proper polymorphism
    virtual ~Vehicle() {}

    // Task 4: Local Variables and Model Update
    void updateModel(string newModelName) {
        // Use a local variable to temporarily store the new model
        string tempModel = newModelName;
        this->model = tempModel;
    }

    // Task 2: Method to be overridden
    virtual void displayInfo() const {
        cout << "Brand: " << brand << " | Model: " << model;
    }

    // Getters for file handling
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    virtual string getType() const = 0; // Pure virtual for identification
};

// Initialize static member
int Vehicle::count = 0;

// Task 2: Derived Class Car
class Car : public Vehicle {
private:
    int seats;

public:
    Car(string b, string m, int s) : Vehicle(b, m) {
        // Task 6: Exception Handling for seats
        if (s < 0) {
            throw runtime_error("Invalid number of seats: Cannot be negative.");
        }
        seats = s;
    }

    // Task 2: Overriding displayInfo
    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << " | Seats: " << seats << " (Car)" << endl;
    }

    string getType() const override { return "Car"; }
    int getSeats() const { return seats; }
};

// Task 2: Derived Class Motorbike
class Motorbike : public Vehicle {
private:
    double engineCapacity;

public:
    Motorbike(string b, string m, double ec) : Vehicle(b, m) {
        // Task 6: Exception Handling for engine capacity
        if (ec < 0) {
            throw runtime_error("Invalid engine capacity: Cannot be negative.");
        }
        engineCapacity = ec;
    }

    // Task 2: Overriding displayInfo
    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << " | Engine: " << engineCapacity << "cc (Motorbike)" << endl;
    }

    string getType() const override { return "Motorbike"; }
    double getEngine() const { return engineCapacity; }
};

// Task 5: File Handling Functions
void saveToFile(Vehicle* fleet[], int size) {
    ofstream outFile("vehicles.txt");
    if (outFile.is_open()) {
        for (int i = 0; i < size; i++) {
            outFile << fleet[i]->getType() << "," 
                    << fleet[i]->getBrand() << "," 
                    << fleet[i]->getModel() << endl;
        }
        outFile.close();
        cout << "\nData successfully saved to vehicles.txt" << endl;
    } else {
        cout << "Error: Could not open file for writing." << endl;
    }
}

void readFromFile() {
    ifstream inFile("vehicles.txt");
    string line;
    cout << "\n--- Reading data from file ---" << endl;
    if (inFile.is_open()) {
        while (getline(inFile, line)) {
            cout << line << endl;
        }
        inFile.close();
    } else {
        cout << "Error: Could not open file for reading." << endl;
    }
}

int main() {
    cout << "Welcome to " << companyName << endl;

    // Task 3: Store objects in an array of Vehicle pointers
    const int fleetSize = 4;
    Vehicle* fleet[fleetSize];

    try {
        // Task 3: Create two Car and two Motorbike objects
        fleet[0] = new Car("Toyota", "Camry", 5);
        fleet[1] = new Car("Honda", "Odyssey", 8);
        fleet[2] = new Motorbike("Yamaha", "R1", 998);
        fleet[3] = new Motorbike("Ducati", "Panigale", 1103);

        // Task 4: Demonstrate updateModel on one object
        fleet[0]->updateModel("Camry Hybrid");

        // Task 3: Use the static variable count
        cout << "Total vehicles created: " << Vehicle::count << endl << endl;

        // Task 3: Use a loop with polymorphism to call displayInfo()
        cout << "Current Fleet Info:" << endl;
        for (int i = 0; i < fleetSize; i++) {
            fleet[i]->displayInfo();
        }

        // Task 5: File Handling (Write)
        saveToFile(fleet, fleetSize);

        // Task 5: File Handling (Read)
        readFromFile();

        // Task 6: Demonstrate Exception Handling (Attempting invalid data)
        cout << "\nAttempting to create a vehicle with invalid data..." << endl;
        Car errorCar("Generic", "FailMobile", -2); // This will throw an error

    } catch (const runtime_error& e) {
        cout << "Caught Exception: " << e.what() << endl;
    }

    // Cleanup memory
    for (int i = 0; i < fleetSize; i++) {
        delete fleet[i];
    }

    return 0;
}