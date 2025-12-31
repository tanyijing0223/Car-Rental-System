#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>

using namespace std;

// Data Structures
struct Car {
    string id, model, color, gear;
    double price;
    int quantity;
};

struct Customer {
    string name, ic, contact, password;
};

struct Rental {
    string customerIC, carID, status, dateRented, dateReturned;
};

// Global Helper
void clearScreen() { system("cls"); }

// Function Prototypes
void mainMenu();
void adminLogin();
void adminMenu();
void customerLogin();
void customerRegister();
void customerMenu(Customer currentCust);
void addCar();
void viewCars(bool showDetails);
void viewAllRentals();
void rentCar(Customer c);
void returnCar(Customer c);
void viewMyRentals(Customer c);
void updateCarQuantity(string id, int change);

int main() {
    mainMenu();
    return 0;
}

void mainMenu() {
    int choice;
    while (true) {
        clearScreen();
        cout << "====================================" << endl;
        cout << "         CAR RENTAL SYSTEM          " << endl;
        cout << "====================================" << endl;
        cout << "1. Admin Mode\n2. Customer Mode\n3. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) adminLogin();
        else if (choice == 2) {
            int custChoice;
            cout << "\n1. Login\n2. Register\nChoice: ";
            cin >> custChoice;
            if (custChoice == 1) customerLogin();
            else if (custChoice == 2) customerRegister();
        } else break;
    }
}

// --- Admin Section ---
void adminLogin() {
    clearScreen();
    string pin;
    cout << "------------------------------------" << endl;
    cout << "        ADMIN VERIFICATION          " << endl;
    cout << "------------------------------------" << endl;
    cout << "Enter PIN: ";
    cin >> pin;

    if (pin == "5555") {
        adminMenu();
    } else {
        cout << "\n[ ACCESS DENIED ]" << endl;
        cin.ignore(); cin.get();
    }
}

void adminMenu() {
    int choice;
    while (true) {
        clearScreen();
        cout << "------------------------------------" << endl;
        cout << " [ ACCESS GRANTED ]                 " << endl;
        cout << " YOU ARE NOW IN ADMIN MODE          " << endl;
        cout << "------------------------------------" << endl;
        cout << "1. View Car Details\n2. View Customer Details\n3. Add New Cars\n4. View All Rental History\n5. Logout\nChoice: ";
        cin >> choice;

        if (choice == 1) { viewCars(true); cin.ignore(); cin.get(); }
        else if (choice == 2) {
            clearScreen();
            ifstream file("customer.txt");
            string n, i, co, p;
            cout << left << setw(15) << "NAME" << setw(15) << "IC NUMBER" << setw(15) << "CONTACT" << endl;
            cout << "---------------------------------------------" << endl;
            while (file >> n >> i >> co >> p) 
                cout << left << setw(15) << n << setw(15) << i << setw(15) << co << endl;
            file.close();
            cin.ignore(); cin.get();
        }
        else if (choice == 3) addCar();
        else if (choice == 4) { viewAllRentals(); cin.ignore(); cin.get(); }
        else break;
    }
}

// --- Customer Logic ---
void customerRegister() {
    Customer c;
    cout << "Enter Name: "; cin >> c.name;
    cout << "Enter IC: "; cin >> c.ic;
    cout << "Enter Contact: "; cin >> c.contact;
    cout << "Create Password: "; cin >> c.password;

    ofstream file("customer.txt", ios::app);
    file << c.name << " " << c.ic << " " << c.contact << " " << c.password << endl;
    file.close();
    cout << "Registration Successful!";
    cin.ignore(); cin.get();
}

void customerLogin() {
    string ic, pass;
    cout << "Enter IC: "; cin >> ic;
    cout << "Enter Password: "; cin >> pass;

    ifstream file("customer.txt");
    Customer c, foundCust;
    bool found = false;
    while (file >> c.name >> c.ic >> c.contact >> c.password) {
        if (c.ic == ic && c.password == pass) {
            found = true;
            foundCust = c;
            break;
        }
    }
    file.close();
    if (found) customerMenu(foundCust);
    else { cout << "Invalid Login!"; cin.ignore(); cin.get(); }
}

void customerMenu(Customer currentCust) {
    int choice;
    while (true) {
        clearScreen();
        cout << "CUSTOMER DASHBOARD - Hello, " << currentCust.name << endl;
        cout << "1. Rent a Car\n2. Return a Car\n3. View My History\n4. Logout\nChoice: ";
        cin >> choice;
        if (choice == 1) rentCar(currentCust);
        else if (choice == 2) returnCar(currentCust);
        else if (choice == 3) { viewMyRentals(currentCust); cin.ignore(); cin.get(); }
        else break;
    }
}

// --- Car & Rental Logic ---
void viewCars(bool showDetails) {
    ifstream file("car.txt");
    vector<Car> cars;
    Car c;
    cout << "\n--- AVAILABLE CARS ---" << endl;
    cout << left << setw(5) << "ID" << setw(15) << "MODEL" << setw(10) << "STOCK" << endl;
    while (file >> c.id >> c.model >> c.color >> c.price >> c.gear >> c.quantity) {
        cout << left << setw(5) << c.id << setw(15) << c.model << setw(10) << c.quantity << endl;
        cars.push_back(c);
    }
    file.close();

    if (showDetails) {
        string searchID;
        cout << "\nEnter ID for full details (0 to back): ";
        cin >> searchID;
        for (auto const& car : cars) {
            if (car.id == searchID) {
                cout << "\n[ " << car.model << " Full Details ]" << endl;
                cout << "Color: " << car.color << "\nPrice/Day: RM" << car.price << "\nGear: " << car.gear << "\nStock Left: " << car.quantity << endl;
            }
        }
    }
}

void rentCar(Customer c) {
    clearScreen();
    viewCars(false);
    string carID;
    cout << "\nEnter Car ID to select: "; cin >> carID;

    ifstream file("car.txt");
    Car car;
    bool found = false;
    while (file >> car.id >> car.model >> car.color >> car.price >> car.gear >> car.quantity) {
        if (car.id == carID) { found = true; break; }
    }
    file.close();

    if (!found || car.quantity <= 0) {
        cout << "Car unavailable or not found!"; cin.ignore(); cin.get(); return;
    }

    // Showing details before billing
    clearScreen();
    cout << "------------------------------------" << endl;
    cout << "        CAR SPECIFICATIONS          " << endl;
    cout << "------------------------------------" << endl;
    cout << "Model:      " << car.model << endl;
    cout << "Color:      " << car.color << endl;
    cout << "Gear Type:  " << car.gear << endl;
    cout << "Price/Day:  RM" << car.price << endl;
    cout << "------------------------------------" << endl;

    string dateR;
    int days;
    cout << "Enter Date Rented (e.g., 01/01/2024): "; cin >> dateR;
    cout << "How many days are you renting? "; cin >> days;

    double addOnTotal = 0;
    char opt;
    cout << "Add Insurance (RM20)? (y/n): "; cin >> opt;
    if (opt == 'y') addOnTotal += 20;
    cout << "Add Child Seat (RM15)? (y/n): "; cin >> opt;
    if (opt == 'y') addOnTotal += 15;

    double rentTotal = car.price * days;
    double deposit = 100;
    
    clearScreen();
    cout << "------------------------------------" << endl;
    cout << "          RENTAL BILLING            " << endl;
    cout << "------------------------------------" << endl;
    cout << "Customer:      " << c.name << endl;
    cout << "Car Rented:    " << car.model << endl;
    cout << "Date Rented:   " << dateR << endl;
    cout << "------------------------------------" << endl;
    cout << "Rental Fee:    RM " << rentTotal << endl;
    cout << "Add-ons:       RM " << addOnTotal << endl;
    cout << "Deposit:       RM " << deposit << " (Refundable)" << endl;
    cout << "------------------------------------" << endl;
    cout << "TOTAL TO PAY:  RM " << (rentTotal + addOnTotal + deposit) << endl;
    cout << "------------------------------------" << endl;
    
    cout << "Confirm Transaction? (y/n): "; cin >> opt;
    if (opt == 'y') {
        ofstream rFile("rental.txt", ios::app);
        // Format: IC CarID Status DateRented DateReturned
        rFile << c.ic << " " << carID << " " << "Not_Yet_Returned" << " " << dateR << " " << "N/A" << endl;
        rFile.close();
        updateCarQuantity(carID, -1);
        cout << "\nCar Rented Successfully!";
    }
    cin.ignore(); cin.get();
}

void returnCar(Customer c) {
    clearScreen();
    ifstream file("rental.txt");
    vector<Rental> rentals;
    Rental r;
    bool foundAny = false;

    cout << "--- YOUR ACTIVE RENTALS ---" << endl;
    cout << left << setw(10) << "CAR ID" << setw(15) << "DATE RENTED" << endl;
    while (file >> r.customerIC >> r.carID >> r.status >> r.dateRented >> r.dateReturned) {
        if (r.customerIC == c.ic && r.status == "Not_Yet_Returned") {
            cout << left << setw(10) << r.carID << setw(15) << r.dateRented << endl;
            foundAny = true;
        }
        rentals.push_back(r);
    }
    file.close();

    if (!foundAny) {
        cout << "No cars to return.";
        cin.ignore(); cin.get();
        return;
    }

    string returnID, dateRet;
    cout << "\nEnter Car ID to return: "; cin >> returnID;
    cout << "Enter Today's Date (Return Date): "; cin >> dateRet;

    bool updated = false;
    for (auto &rec : rentals) {
        if (rec.customerIC == c.ic && rec.carID == returnID && rec.status == "Not_Yet_Returned") {
            rec.status = "Returned";
            rec.dateReturned = dateRet;
            updated = true;
            break;
        }
    }

    if (updated) {
        ofstream outFile("rental.txt");
        for (auto const& rec : rentals) {
            outFile << rec.customerIC << " " << rec.carID << " " << rec.status << " " << rec.dateRented << " " << rec.dateReturned << endl;
        }
        updateCarQuantity(returnID, 1);
        cout << "\nCar Returned! Your RM100 deposit has been refunded." << endl;
    } else {
        cout << "Invalid Selection.";
    }
    cin.ignore(); cin.get();
}

void viewMyRentals(Customer c) {
    ifstream file("rental.txt");
    Rental r;
    cout << "\n--- YOUR HISTORY ---" << endl;
    cout << left << setw(10) << "CAR ID" << setw(18) << "STATUS" << setw(12) << "RENTED" << "RETURNED" << endl;
    while (file >> r.customerIC >> r.carID >> r.status >> r.dateRented >> r.dateReturned) {
        if (r.customerIC == c.ic) {
            cout << left << setw(10) << r.carID << setw(18) << r.status << setw(12) << r.dateRented << r.dateReturned << endl;
        }
    }
    file.close();
}

void viewAllRentals() {
    clearScreen();
    ifstream file("rental.txt");
    Rental r;
    cout << "\n--- ALL CUSTOMER RENTALS ---" << endl;
    cout << left << setw(15) << "CUST_IC" << setw(10) << "CAR" << setw(18) << "STATUS" << "RENT_DATE" << endl;
    while (file >> r.customerIC >> r.carID >> r.status >> r.dateRented >> r.dateReturned) {
        cout << left << setw(15) << r.customerIC << setw(10) << r.carID << setw(18) << r.status << r.dateRented << endl;
    }
    file.close();
}

void updateCarQuantity(string id, int change) {
    ifstream file("car.txt");
    vector<Car> cars;
    Car c;
    while (file >> c.id >> c.model >> c.color >> c.price >> c.gear >> c.quantity) {
        if (c.id == id) c.quantity += change;
        cars.push_back(c);
    }
    file.close();

    ofstream outFile("car.txt");
    for (auto const& car : cars) {
        outFile << car.id << " " << car.model << " " << car.color << " " << car.price << " " << car.gear << " " << car.quantity << endl;
    }
}

void addCar() {
    Car c;
    cout << "Car ID: "; cin >> c.id;
    cout << "Model: "; cin >> c.model;
    cout << "Color: "; cin >> c.color;
    cout << "Price/Day: "; cin >> c.price;
    cout << "Gear: "; cin >> c.gear;
    cout << "Quantity: "; cin >> c.quantity;

    ofstream file("car.txt", ios::app);
    file << c.id << " " << c.model << " " << c.color << " " << c.price << " " << c.gear << " " << c.quantity << endl;
    file.close();
}