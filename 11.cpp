#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>

using namespace std;

// ---------- Get Current Date & Time ----------
string currentDateTime() {
    time_t now = time(0);
    char* dt = ctime(&now);
    return string(dt); // includes newline
}

// ---------- Base Class ----------
class Person {
protected:
    string name;
public:
    Person(string n = "") { name = n; }
    virtual void display() = 0;
    virtual ~Person() {}
};

// ---------- Customer Class ----------
class Customer : public Person {
    int customerId;
    static int idCounter;

public:
    Customer(string n = "", int id = 0) : Person(n) {
        if (id == 0)
            customerId = ++idCounter;
        else {
            customerId = id;
            if (id > idCounter)
                idCounter = id;
        }
    }

    void display() {
        cout << "ID: " << customerId << " | Name: " << name << endl;
    }

    string toFileString() {
        stringstream ss;
        ss << customerId << "," << name;
        return ss.str();
    }
};

int Customer::idCounter = 0;

// ---------- Room Class ----------
class Room {
    int roomNumber;
    string type;
    double price;
    bool isBooked;
    string bookingTime;
    string checkoutTime;

public:
    Room(int rn = 0, string t = "", double p = 0, bool b = false,
         string bt = "N/A", string ct = "N/A") {
        roomNumber = rn;
        type = t;
        price = p;
        isBooked = b;
        bookingTime = bt;
        checkoutTime = ct;
    }

    int getRoomNumber() { return roomNumber; }
    bool booked() { return isBooked; }

    void book() {
        isBooked = true;
        bookingTime = currentDateTime();
        checkoutTime = "N/A";
    }

    void release() {
        isBooked = false;
        checkoutTime = currentDateTime();
    }

    void display() {
        cout << "Room: " << roomNumber
             << " | Type: " << type
             << " | Price: " << price
             << " | Status: " << (isBooked ? "Booked" : "Available") << endl;
        cout << "   Booking Time: " << bookingTime;
        cout << "   Checkout Time: " << checkoutTime << endl;
    }

    string toFileString() {
        stringstream ss;
        ss << roomNumber << "," << type << "," << price << ","
           << isBooked << "," << bookingTime << "," << checkoutTime;
        return ss.str();
    }
};

// ---------- Hotel Class ----------
class Hotel {
    vector<Customer> customers;
    vector<Room> rooms;

public:
    Hotel() { loadData(); }

    void saveData() {
        ofstream roomFile("rooms.txt");
        for (int i = 0; i < rooms.size(); i++)
            roomFile << rooms[i].toFileString() << endl;
        roomFile.close();

        ofstream custFile("customers.txt");
        for (int i = 0; i < customers.size(); i++)
            custFile << customers[i].toFileString() << endl;
        custFile.close();
    }

    void loadData() {
        rooms.clear();
        customers.clear();

        ifstream roomFile("rooms.txt");
        string line;
        while (getline(roomFile, line)) {
            int rn, booked;
            string type, bt, ct;
            double price;

            stringstream ss(line);
            ss >> rn; ss.ignore();
            getline(ss, type, ',');
            ss >> price; ss.ignore();
            ss >> booked; ss.ignore();
            getline(ss, bt, ',');
            getline(ss, ct);

            rooms.push_back(Room(rn, type, price, booked, bt, ct));
        }
        roomFile.close();

        ifstream custFile("customers.txt");
        while (getline(custFile, line)) {
            int id;
            string name;
            stringstream ss(line);
            ss >> id; ss.ignore();
            getline(ss, name);
            customers.push_back(Customer(name, id));
        }
        custFile.close();
    }

    void addRoom() {
        int rno;
        string type;
        double price;

        cout << "Enter Room No: ";
        cin >> rno; cin.ignore();
        cout << "Enter Type: ";
        getline(cin, type);
        cout << "Enter Price: ";
        cin >> price;

        rooms.push_back(Room(rno, type, price));
        saveData();
        cout << "Room Added Successfully\n";
    }

    void viewRooms() {
        for (int i = 0; i < rooms.size(); i++)
            rooms[i].display();
    }

    void addCustomer() {
        string name;
        cin.ignore();
        cout << "Enter Customer Name: ";
        getline(cin, name);

        customers.push_back(Customer(name));
        saveData();
        cout << "Customer Added Successfully\n";
    }

    void viewCustomers() {
        for (int i = 0; i < customers.size(); i++)
            customers[i].display();
    }

    void bookRoom() {
        int rno;
        cout << "Enter Room Number: ";
        cin >> rno;

        for (int i = 0; i < rooms.size(); i++) {
            if (rooms[i].getRoomNumber() == rno) {
                if (rooms[i].booked())
                    cout << "Room Already Booked\n";
                else {
                    rooms[i].book();
                    saveData();
                    cout << "Room Booked Successfully\n";
                }
                return;
            }
        }
        cout << "Room Not Found\n";
    }

    void checkout() {
        int rno;
        cout << "Enter Room Number: ";
        cin >> rno;

        for (int i = 0; i < rooms.size(); i++) {
            if (rooms[i].getRoomNumber() == rno) {
                rooms[i].release();
                saveData();
                cout << "Checkout Successful\n";
                return;
            }
        }
        cout << "Room Not Found\n";
    }

    void menu() {
        int choice;
        do {
            cout << "\n1. Add Room";
            cout << "\n2. View Rooms";
            cout << "\n3. Add Customer";
            cout << "\n4. View Customers";
            cout << "\n5. Book Room";
            cout << "\n6. Checkout";
            cout << "\n0. Exit";
            cout << "\nEnter Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addRoom(); break;
                case 2: viewRooms(); break;
                case 3: addCustomer(); break;
                case 4: viewCustomers(); break;
                case 5: bookRoom(); break;
                case 6: checkout(); break;
            }
        } while (choice != 0);
    }
};

// ---------- Main ----------
int main() {
    Hotel h;
    h.menu();
    return 0;
}
