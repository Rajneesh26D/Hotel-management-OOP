#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <limits>

using namespace std;

// Base class for common properties
class Person {
protected:
    string name;
    int age;
    string phone;
    string email;

public:
    Person() : age(0) {}
    Person(string n, int a, string p, string e) : name(n), age(a), phone(p), email(e) {}
    
    // Getters
    string getName() const { return name; }
    int getAge() const { return age; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }
    
    // Setters
    void setName(string n) { name = n; }
    void setAge(int a) { age = a; }
    void setPhone(string p) { phone = p; }
    void setEmail(string e) { email = e; }
    
    virtual void displayInfo() const {
        cout << "Name: " << name << "\n";
        cout << "Age: " << age << "\n";
        cout << "Phone: " << phone << "\n";
        cout << "Email: " << email << "\n";
    }
};

// Student class inheriting from Person
class Student : public Person {
private:
    int studentId;
    string course;
    string address;
    string emergencyContact;
    bool isActive;

public:
    Student() : Person(), studentId(0), isActive(true) {}
    
    Student(string n, int a, string p, string e, int id, string c, string addr, string emergency)
        : Person(n, a, p, e), studentId(id), course(c), address(addr), emergencyContact(emergency), isActive(true) {}
    
    // Getters
    int getStudentId() const { return studentId; }
    string getCourse() const { return course; }
    string getAddress() const { return address; }
    string getEmergencyContact() const { return emergencyContact; }
    bool getIsActive() const { return isActive; }
    
    // Setters
    void setStudentId(int id) { studentId = id; }
    void setCourse(string c) { course = c; }
    void setAddress(string addr) { address = addr; }
    void setEmergencyContact(string emergency) { emergencyContact = emergency; }
    void setIsActive(bool active) { isActive = active; }
    
    void displayInfo() const override {
        cout << "\n--- STUDENT INFORMATION ---" << endl;
        Person::displayInfo();
        cout << "Student ID: " << studentId << "\n";
        cout << "Course: " << course << "\n";
        cout << "Address: " << address << "\n";
        cout << "Emergency Contact: " << emergencyContact << "\n";
        cout << "Status: " << (isActive ? "Active" : "Inactive") << "\n";
        cout << "---------------------------" << endl;
    }
    
    // File operations
    void saveToFile(ofstream& file) const {
        file << studentId << "|" << name << "|" << age << "|" << phone << "|" 
             << email << "|" << course << "|" << address << "|" << emergencyContact 
             << "|" << isActive << "\n";
    }
    
    void loadFromFile(string data) {
        size_t pos = 0;
        vector<string> tokens;
        
        while ((pos = data.find("|")) != string::npos) {
            tokens.push_back(data.substr(0, pos));
            data.erase(0, pos + 1);
        }
        tokens.push_back(data);
        
        if (tokens.size() >= 9) {
            studentId = stoi(tokens[0]);
            name = tokens[1];
            age = stoi(tokens[2]);
            phone = tokens[3];
            email = tokens[4];
            course = tokens[5];
            address = tokens[6];
            emergencyContact = tokens[7];
            isActive = (tokens[8] == "1");
        }
    }
};

// Room class
class Room {
private:
    int roomNumber;
    int capacity;
    int currentOccupancy;
    double rentPerMonth;
    bool isAvailable;
    vector<int> occupantIds;
    string roomType;

public:
    Room() : roomNumber(0), capacity(0), currentOccupancy(0), rentPerMonth(0.0), isAvailable(true) {}
    
    Room(int num, int cap, double rent, string type) 
        : roomNumber(num), capacity(cap), currentOccupancy(0), rentPerMonth(rent), 
          isAvailable(true), roomType(type) {}
    
    // Getters
    int getRoomNumber() const { return roomNumber; }
    int getCapacity() const { return capacity; }
    int getCurrentOccupancy() const { return currentOccupancy; }
    double getRentPerMonth() const { return rentPerMonth; }
    bool getIsAvailable() const { return isAvailable; }
    string getRoomType() const { return roomType; }
    vector<int> getOccupantIds() const { return occupantIds; }
    
    // Room management methods
    bool addOccupant(int studentId) {
        if (currentOccupancy < capacity) {
            occupantIds.push_back(studentId);
            currentOccupancy++;
            if (currentOccupancy == capacity) {
                isAvailable = false;
            }
            return true;
        }
        return false;
    }
    
    bool removeOccupant(int studentId) {
        auto it = find(occupantIds.begin(), occupantIds.end(), studentId);
        if (it != occupantIds.end()) {
            occupantIds.erase(it);
            currentOccupancy--;
            isAvailable = true;
            return true;
        }
        return false;
    }
    
    void displayRoomInfo() const {
        cout << "\n--- ROOM INFORMATION ---" << endl;
        cout << "Room Number: " << roomNumber << endl;
        cout << "Room Type: " << roomType << endl;
        cout << "Capacity: " << capacity << endl;
        cout << "Current Occupancy: " << currentOccupancy << endl;
        cout << "Rent per Month: $" << fixed << setprecision(2) << rentPerMonth << endl;
        cout << "Status: " << (isAvailable ? "Available" : "Full") << endl;
        
        if (!occupantIds.empty()) {
            cout << "Occupant IDs: ";
            for (size_t i = 0; i < occupantIds.size(); i++) {
                cout << occupantIds[i];
                if (i < occupantIds.size() - 1) cout << ", ";
            }
            cout << endl;
        }
        cout << "------------------------" << endl;
    }
    
    void saveToFile(ofstream& file) const {
        file << roomNumber << "|" << capacity << "|" << currentOccupancy << "|" 
             << rentPerMonth << "|" << isAvailable << "|" << roomType << "|";
        
        for (size_t i = 0; i < occupantIds.size(); i++) {
            file << occupantIds[i];
            if (i < occupantIds.size() - 1) file << ",";
        }
        file << "\n";
    }
    
    void loadFromFile(string data) {
        size_t pos = 0;
        vector<string> tokens;
        
        while ((pos = data.find("|")) != string::npos) {
            tokens.push_back(data.substr(0, pos));
            data.erase(0, pos + 1);
        }
        tokens.push_back(data);
        
        if (tokens.size() >= 7) {
            roomNumber = stoi(tokens[0]);
            capacity = stoi(tokens[1]);
            currentOccupancy = stoi(tokens[2]);
            rentPerMonth = stod(tokens[3]);
            isAvailable = (tokens[4] == "1");
            roomType = tokens[5];
            
            // Parse occupant IDs
            if (!tokens[6].empty()) {
                size_t pos2 = 0;
                string occupants = tokens[6];
                while ((pos2 = occupants.find(",")) != string::npos) {
                    occupantIds.push_back(stoi(occupants.substr(0, pos2)));
                    occupants.erase(0, pos2 + 1);
                }
                if (!occupants.empty()) {
                    occupantIds.push_back(stoi(occupants));
                }
            }
        }
    }
};

// Payment class
class Payment {
private:
    int paymentId;
    int studentId;
    int roomNumber;
    double amount;
    string paymentDate;
    string paymentMethod;
    bool isPaid;

public:
    Payment() : paymentId(0), studentId(0), roomNumber(0), amount(0.0), isPaid(false) {}
    
    Payment(int pId, int sId, int rNum, double amt, string date, string method)
        : paymentId(pId), studentId(sId), roomNumber(rNum), amount(amt), 
          paymentDate(date), paymentMethod(method), isPaid(true) {}
    
    // Getters
    int getPaymentId() const { return paymentId; }
    int getStudentId() const { return studentId; }
    int getRoomNumber() const { return roomNumber; }
    double getAmount() const { return amount; }
    string getPaymentDate() const { return paymentDate; }
    string getPaymentMethod() const { return paymentMethod; }
    bool getIsPaid() const { return isPaid; }
    
    void displayPaymentInfo() const {
        cout << "\n--- PAYMENT INFORMATION ---" << endl;
        cout << "Payment ID: " << paymentId << endl;
        cout << "Student ID: " << studentId << endl;
        cout << "Room Number: " << roomNumber << endl;
        cout << "Amount: $" << fixed << setprecision(2) << amount << endl;
        cout << "Date: " << paymentDate << endl;
        cout << "Method: " << paymentMethod << endl;
        cout << "Status: " << (isPaid ? "Paid" : "Pending") << endl;
        cout << "---------------------------" << endl;
    }
    
    void saveToFile(ofstream& file) const {
        file << paymentId << "|" << studentId << "|" << roomNumber << "|" 
             << amount << "|" << paymentDate << "|" << paymentMethod << "|" << isPaid << "\n";
    }
    
    void loadFromFile(string data) {
        size_t pos = 0;
        vector<string> tokens;
        
        while ((pos = data.find("|")) != string::npos) {
            tokens.push_back(data.substr(0, pos));
            data.erase(0, pos + 1);
        }
        tokens.push_back(data);
        
        if (tokens.size() >= 7) {
            paymentId = stoi(tokens[0]);
            studentId = stoi(tokens[1]);
            roomNumber = stoi(tokens[2]);
            amount = stod(tokens[3]);
            paymentDate = tokens[4];
            paymentMethod = tokens[5];
            isPaid = (tokens[6] == "1");
        }
    }
};

// Main Hostel Management System class
class HostelManagementSystem {
private:
    vector<Student> students;
    vector<Room> rooms;
    vector<Payment> payments;
    int nextStudentId;
    int nextPaymentId;

public:
    HostelManagementSystem() : nextStudentId(1001), nextPaymentId(1) {
        loadAllData();
        initializeRooms();
    }
    
    ~HostelManagementSystem() {
        saveAllData();
    }
    
    void initializeRooms() {
        if (rooms.empty()) {
            // Initialize some default rooms
            rooms.push_back(Room(101, 2, 500.0, "Double"));
            rooms.push_back(Room(102, 2, 500.0, "Double"));
            rooms.push_back(Room(103, 4, 300.0, "Shared"));
            rooms.push_back(Room(104, 4, 300.0, "Shared"));
            rooms.push_back(Room(201, 1, 800.0, "Single"));
            rooms.push_back(Room(202, 1, 800.0, "Single"));
        }
    }
    
    // Student Management
    void addStudent() {
        string name, phone, email, course, address, emergency;
        int age;
        
        cout << "\n--- ADD NEW STUDENT ---" << endl;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter Phone: ";
        getline(cin, phone);
        cout << "Enter Email: ";
        getline(cin, email);
        cout << "Enter Course: ";
        getline(cin, course);
        cout << "Enter Address: ";
        getline(cin, address);
        cout << "Enter Emergency Contact: ";
        getline(cin, emergency);
        
        Student newStudent(name, age, phone, email, nextStudentId, course, address, emergency);
        students.push_back(newStudent);
        
        cout << "\nStudent added successfully with ID: " << nextStudentId << endl;
        nextStudentId++;
    }
    
    void displayAllStudents() {
        if (students.empty()) {
            cout << "\nNo students found!" << endl;
            return;
        }
        
        cout << "\n--- ALL STUDENTS ---" << endl;
        cout << left << setw(8) << "ID" << setw(20) << "Name" << setw(15) << "Course" 
             << setw(15) << "Phone" << setw(10) << "Status" << endl;
        cout << string(68, '-') << endl;
        
        for (const auto& student : students) {
            cout << left << setw(8) << student.getStudentId() 
                 << setw(20) << student.getName()
                 << setw(15) << student.getCourse()
                 << setw(15) << student.getPhone()
                 << setw(10) << (student.getIsActive() ? "Active" : "Inactive") << endl;
        }
    }

    void checkPaymentStatus() {
    int studentId;
    
    cout << "\n--- CHECK PAYMENT STATUS ---" << endl;
    cout << "Enter Student ID: ";
    cin >> studentId;
    
    // Find student's room
    int roomNumber = -1;
    bool roomFound = false;
    for (const auto& room : rooms) {
        auto occupants = room.getOccupantIds();
        if (find(occupants.begin(), occupants.end(), studentId) != occupants.end()) {
            roomNumber = room.getRoomNumber();
            roomFound = true;
            break;
        }
    }
    
    if (!roomFound) {
        cout << "\nStudent not allocated to any room!" << endl;
        return;
    }
    
    // Check payment status
    bool paymentFound = false;
    for (const auto& payment : payments) {
        if (payment.getStudentId() == studentId && 
            payment.getRoomNumber() == roomNumber) {
            cout << "\nPayment Status: PAID" << endl;
            payment.displayPaymentInfo();
            paymentFound = true;
            break;
        }
    }
    
    if (!paymentFound) {
        cout << "\nPayment Status: NOT PAID" << endl;
        cout << "Student ID: " << studentId << endl;
        cout << "Room Number: " << roomNumber << endl;
        cout << "Payment pending for this room." << endl;
    }
}
    
    void searchStudent() {
        int id;
        cout << "\nEnter Student ID to search: ";
        cin >> id;
        
        auto it = find_if(students.begin(), students.end(),
                         [id](const Student& s) { return s.getStudentId() == id; });
        
        if (it != students.end()) {
            it->displayInfo();
        } else {
            cout << "\nStudent not found!" << endl;
        }
    }
    
    // Room Management
    void displayAllRooms() {
        if (rooms.empty()) {
            cout << "\nNo rooms found!" << endl;
            return;
        }
        
        cout << "\n--- ALL ROOMS ---" << endl;
        cout << left << setw(8) << "Room#" << setw(12) << "Type" << setw(10) << "Capacity" 
             << setw(12) << "Occupancy" << setw(12) << "Rent($)" << setw(12) << "Status" << endl;
        cout << string(66, '-') << endl;
        
        for (const auto& room : rooms) {
            cout << left << setw(8) << room.getRoomNumber()
                 << setw(12) << room.getRoomType()
                 << setw(10) << room.getCapacity()
                 << setw(12) << room.getCurrentOccupancy()
                 << setw(12) << fixed << setprecision(0) << room.getRentPerMonth()
                 << setw(12) << (room.getIsAvailable() ? "Available" : "Full") << endl;
        }
    }
    
    void allocateRoom() {
        int studentId, roomNumber;
        
        cout << "\n--- ROOM ALLOCATION ---" << endl;
        cout << "Enter Student ID: ";
        cin >> studentId;
        
        // Check if student exists
        auto studentIt = find_if(students.begin(), students.end(),
                                [studentId](const Student& s) { return s.getStudentId() == studentId; });
        
        if (studentIt == students.end()) {
            cout << "\nStudent not found!" << endl;
            return;
        }
        
        // Check if student already has a room
        for (const auto& room : rooms) {
            auto occupants = room.getOccupantIds();
            if (find(occupants.begin(), occupants.end(), studentId) != occupants.end()) {
                cout << "\nStudent already allocated to Room " << room.getRoomNumber() << endl;
                return;
            }
        }
        
        displayAllRooms();
        cout << "\nEnter Room Number to allocate: ";
        cin >> roomNumber;
        
        auto roomIt = find_if(rooms.begin(), rooms.end(),
                             [roomNumber](const Room& r) { return r.getRoomNumber() == roomNumber; });
        
        if (roomIt != rooms.end()) {
            if (roomIt->addOccupant(studentId)) {
                cout << "\nRoom allocated successfully!" << endl;
                cout << "Student " << studentIt->getName() << " allocated to Room " << roomNumber << endl;
            } else {
                cout << "\nRoom is full!" << endl;
            }
        } else {
            cout << "\nRoom not found!" << endl;
        }
    }
    
    void deallocateRoom() {
        int studentId;
        
        cout << "\n--- ROOM DEALLOCATION ---" << endl;
        cout << "Enter Student ID: ";
        cin >> studentId;
        
        bool found = false;
        for (auto& room : rooms) {
            if (room.removeOccupant(studentId)) {
                cout << "\nRoom deallocated successfully!" << endl;
                cout << "Student removed from Room " << room.getRoomNumber() << endl;
                found = true;
                break;
            }
        }
        
        if (!found) {
            cout << "\nStudent not found in any room!" << endl;
        }
    }
    
    // Payment Management
    // Payment Management - UPDATED VERSION
void recordPayment() {
    int studentId, roomNumber;
    double amount;
    string method;
    
    cout << "\n--- RECORD PAYMENT ---" << endl;
    cout << "Enter Student ID: ";
    cin >> studentId;
    
    // Find student's room
    bool roomFound = false;
    for (const auto& room : rooms) {
        auto occupants = room.getOccupantIds();
        if (find(occupants.begin(), occupants.end(), studentId) != occupants.end()) {
            roomNumber = room.getRoomNumber();
            amount = room.getRentPerMonth();
            roomFound = true;
            break;
        }
    }
    
    if (!roomFound) {
        cout << "\nStudent not allocated to any room!" << endl;
        return;
    }
    
    // CHECK IF PAYMENT ALREADY EXISTS FOR THIS STUDENT AND ROOM
    bool paymentExists = false;
    for (const auto& payment : payments) {
        if (payment.getStudentId() == studentId && 
            payment.getRoomNumber() == roomNumber && 
            payment.getIsPaid()) {
            paymentExists = true;
            break;
        }
    }
    
    if (paymentExists) {
        cout << "\nPayment already done!" << endl;
        cout << "Student ID " << studentId << " has already made payment for Room " << roomNumber << endl;
        cout << "Cannot add duplicate payment record." << endl;
        return;
    }
    
    // If no existing payment found, proceed with new payment
    cin.ignore();
    cout << "Payment Method (Cash/Card/Online): ";
    getline(cin, method);
    
    // Get current date (simplified)
    time_t now = time(0);
    char* dt = ctime(&now);
    string date(dt);
    date.pop_back(); // Remove newline
    
    Payment newPayment(nextPaymentId, studentId, roomNumber, amount, date, method);
    payments.push_back(newPayment);
    
    cout << "\nPayment recorded successfully!" << endl;
    cout << "Payment ID: " << nextPaymentId << endl;
    cout << "Student ID: " << studentId << endl;
    cout << "Room Number: " << roomNumber << endl;
    cout << "Amount: $" << fixed << setprecision(2) << amount << endl;
    cout << "Payment Method: " << method << endl;
    
    nextPaymentId++;
}

    
    void displayPaymentHistory() {
        if (payments.empty()) {
            cout << "\nNo payment records found!" << endl;
            return;
        }
        
        cout << "\n--- PAYMENT HISTORY ---" << endl;
        cout << left << setw(10) << "Pay ID" << setw(12) << "Student ID" << setw(10) << "Room#" 
             << setw(12) << "Amount($)" << setw(15) << "Method" << setw(10) << "Status" << endl;
        cout << string(69, '-') << endl;
        
        for (const auto& payment : payments) {
            cout << left << setw(10) << payment.getPaymentId()
                 << setw(12) << payment.getStudentId()
                 << setw(10) << payment.getRoomNumber()
                 << setw(12) << fixed << setprecision(2) << payment.getAmount()
                 << setw(15) << payment.getPaymentMethod()
                 << setw(10) << (payment.getIsPaid() ? "Paid" : "Pending") << endl;
        }
    }
    
    // File Operations
    void saveAllData() {
        // Save students
        ofstream studentFile("students.txt");
        for (const auto& student : students) {
            student.saveToFile(studentFile);
        }
        studentFile.close();
        
        // Save rooms
        ofstream roomFile("rooms.txt");
        for (const auto& room : rooms) {
            room.saveToFile(roomFile);
        }
        roomFile.close();
        
        // Save payments
        ofstream paymentFile("payments.txt");
        for (const auto& payment : payments) {
            payment.saveToFile(paymentFile);
        }
        paymentFile.close();
        
        // Save IDs
        ofstream idFile("ids.txt");
        idFile << nextStudentId << "\n" << nextPaymentId << "\n";
        idFile.close();
    }
    
    void loadAllData() {
        // Load students
        ifstream studentFile("students.txt");
        string line;
        while (getline(studentFile, line)) {
            Student student;
            student.loadFromFile(line);
            students.push_back(student);
        }
        studentFile.close();
        
        // Load rooms
        ifstream roomFile("rooms.txt");
        while (getline(roomFile, line)) {
            Room room;
            room.loadFromFile(line);
            rooms.push_back(room);
        }
        roomFile.close();
        
        // Load payments
        ifstream paymentFile("payments.txt");
        while (getline(paymentFile, line)) {
            Payment payment;
            payment.loadFromFile(line);
            payments.push_back(payment);
        }
        paymentFile.close();
        
        // Load IDs
        ifstream idFile("ids.txt");
        if (idFile.is_open()) {
            idFile >> nextStudentId >> nextPaymentId;
            idFile.close();
        }
    }
    
    // Simple Menu System
    void displayMainMenu() {
        cout << "\n========================================" << endl;
        cout << "        HOSTEL MANAGEMENT SYSTEM       " << endl;
        cout << "========================================" << endl;
        cout << "  1. Student Management" << endl;
        cout << "  2. Room Management" << endl;
        cout << "  3. Payment Management" << endl;
        cout << "  4. Reports & Analytics" << endl;
        cout << "  5. Exit" << endl;
        cout << "========================================" << endl;
        cout << "Enter your choice: ";
    }
    
    void studentMenu() {
        int choice;
        do {
            cout << "\n========================================" << endl;
            cout << "         STUDENT MANAGEMENT" << endl;
            cout << "========================================" << endl;
            cout << "  1. Add New Student" << endl;
            cout << "  2. Display All Students" << endl;
            cout << "  3. Search Student" << endl;
            cout << "  4. Back to Main Menu" << endl;
            cout << "========================================" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1: addStudent(); break;
                case 2: displayAllStudents(); break;
                case 3: searchStudent(); break;
                case 4: break;
                default: cout << "\nInvalid choice!" << endl;
            }
        } while (choice != 4);
    }
    
    void roomMenu() {
        int choice;
        do {
            cout << "\n========================================" << endl;
            cout << "          ROOM MANAGEMENT" << endl;
            cout << "========================================" << endl;
            cout << "  1. Display All Rooms" << endl;
            cout << "  2. Allocate Room" << endl;
            cout << "  3. Deallocate Room" << endl;
            cout << "  4. Back to Main Menu" << endl;
            cout << "========================================" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1: displayAllRooms(); break;
                case 2: allocateRoom(); break;
                case 3: deallocateRoom(); break;
                case 4: break;
                default: cout << "\nInvalid choice!" << endl;
            }
        } while (choice != 4);
    }
    
    void paymentMenu() {
    int choice;
    do {
        cout << "\n========================================" << endl;
        cout << "         PAYMENT MANAGEMENT" << endl;
        cout << "========================================" << endl;
        cout << "  1. Record Payment" << endl;
        cout << "  2. Display Payment History" << endl;
        cout << "  3. Check Payment Status" << endl;  // NEW OPTION
        cout << "  4. Back to Main Menu" << endl;
        cout << "========================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: recordPayment(); break;
            case 2: displayPaymentHistory(); break;
            case 3: checkPaymentStatus(); break;  // NEW FUNCTION
            case 4: break;
            default: cout << "\nInvalid choice!" << endl;
        }
    } while (choice != 4);
}

    
    void generateReports() {
        cout << "\n========================================" << endl;
        cout << "         REPORTS & ANALYTICS" << endl;
        cout << "========================================" << endl;
        
        int totalStudents = students.size();
        int activeStudents = count_if(students.begin(), students.end(),
                                     [](const Student& s) { return s.getIsActive(); });
        
        int totalRooms = rooms.size();
        int occupiedRooms = count_if(rooms.begin(), rooms.end(),
                                    [](const Room& r) { return !r.getIsAvailable(); });
        
        double totalRevenue = 0;
        for (const auto& payment : payments) {
            if (payment.getIsPaid()) {
                totalRevenue += payment.getAmount();
            }
        }
        
        cout << "\nHOSTEL STATISTICS:" << endl;
        cout << "-------------------" << endl;
        cout << "Total Students: " << totalStudents << endl;
        cout << "Active Students: " << activeStudents << endl;
        cout << "Total Rooms: " << totalRooms << endl;
        cout << "Occupied Rooms: " << occupiedRooms << endl;
        cout << "Occupancy Rate: " << fixed << setprecision(1) 
             << (totalRooms > 0 ? (double)occupiedRooms/totalRooms*100 : 0) << "%" << endl;
        cout << "Total Revenue: $" << fixed << setprecision(2) << totalRevenue << endl;
        cout << "Total Payments: " << payments.size() << endl;
    }
    
    void run() {
        int choice;
        
        cout << "\nWelcome to Hostel Management System!\n" << endl;
        
        do {
            displayMainMenu();
            cin >> choice;
            
            switch (choice) {
                case 1: studentMenu(); break;
                case 2: roomMenu(); break;
                case 3: paymentMenu(); break;
                case 4: generateReports(); break;
                case 5: 
                    cout << "\nThank you for using Hostel Management System!" << endl;
                    cout << "Data saved successfully!" << endl;
                    break;
                default: 
                    cout << "\nInvalid choice! Please try again." << endl;
            }
        } while (choice != 5);
    }
};

// Main function
int main() {
    try {
        HostelManagementSystem hms;
        hms.run();
    } catch (const exception& e) {
        cout << "\nError: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
