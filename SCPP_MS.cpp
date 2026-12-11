#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <memory>
#include <limits>

using namespace std;

// ========================= MODEL =========================

class User {
protected:
    int id;
    string name, email, password, role;
public:
    User(int i, string n, string e, string p, string r)
        : id(i), name(n), email(e), password(p), role(r) {}
    virtual ~User() {}
    int getId() const { return id; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getRole() const { return role; }
    bool checkPassword(const string& p) const { return password == p; }
    virtual string dashboardName() const = 0;
    virtual bool canUsePriorityParking() const { return false; }
    virtual void display() const {
        cout << id << " - " << name << " (" << role << ")\n";
    }
};

class Student : public User {
public:
    Student(int i, string n, string e, string p)
        : User(i, n, e, p, "Student") {}
    string dashboardName() const override { return "Student Dashboard"; }
};

class FacultyStaff : public User {
public:
    FacultyStaff(int i, string n, string e, string p)
        : User(i, n, e, p, "Faculty/Staff") {}
    string dashboardName() const override { return "Faculty/Staff Dashboard"; }
    bool canUsePriorityParking() const override { return true; }
};

class SecurityOfficer : public User {
public:
    SecurityOfficer(int i, string n, string e, string p)
        : User(i, n, e, p, "Security Officer") {}
    string dashboardName() const override { return "Security Officer Dashboard"; }
};

class ParkingAdministrator : public User {
public:
    ParkingAdministrator(int i, string n, string e, string p)
        : User(i, n, e, p, "Parking Administrator") {}
    string dashboardName() const override { return "Parking Administrator Dashboard"; }
};

class SystemAdministrator : public User {
public:
    SystemAdministrator(int i, string n, string e, string p)
        : User(i, n, e, p, "System Administrator") {}
    string dashboardName() const override { return "System Administrator Dashboard"; }
};

// Visitor is external and intentionally does NOT inherit from User.
class Visitor {
private:
    string name, phone, licensePlate;
public:
    Visitor(string n = "", string ph = "", string plate = "")
        : name(n), phone(ph), licensePlate(plate) {}
    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getLicensePlate() const { return licensePlate; }
};

class Vehicle {
private:
    int vehicleId, ownerId;
    string plateNumber, model, color;
public:
    Vehicle(int id, int owner, string plate, string m, string c)
        : vehicleId(id), ownerId(owner), plateNumber(plate), model(m), color(c) {}
    int getId() const { return vehicleId; }
    int getOwnerId() const { return ownerId; }
    string getPlate() const { return plateNumber; }
    string getModel() const { return model; }
    string getColor() const { return color; }
    void display() const {
        cout << "Vehicle ID: " << vehicleId << " | Owner ID: " << ownerId
             << " | Plate: " << plateNumber << " | Model: " << model
             << " | Color: " << color << '\n';
    }
};

class ParkingPermit {
private:
    int permitId, userId;
    string plateNumber, type, status, expiryDate;
public:
    ParkingPermit(int id, int uid, string plate, string t, string s, string exp)
        : permitId(id), userId(uid), plateNumber(plate), type(t), status(s), expiryDate(exp) {}
    int getId() const { return permitId; }
    int getUserId() const { return userId; }
    string getPlate() const { return plateNumber; }
    string getType() const { return type; }
    string getStatus() const { return status; }
    string getExpiryDate() const { return expiryDate; }
    void setStatus(const string& s) { status = s; }
    void display() const {
        cout << "Permit #" << permitId << " | Plate: " << plateNumber
             << " | Type: " << type << " | Status: " << status
             << " | Expiry: " << expiryDate << '\n';
    }
};

class Reservation {
private:
    int reservationId, userId, spaceId;
    string plateNumber, date, startTime, endTime, status;
public:
    Reservation(int id, int uid, int sid, string plate, string d,
                string start, string end, string st = "Confirmed")
        : reservationId(id), userId(uid), spaceId(sid), plateNumber(plate),
          date(d), startTime(start), endTime(end), status(st) {}
    int getId() const { return reservationId; }
    int getUserId() const { return userId; }
    int getSpaceId() const { return spaceId; }
    string getPlate() const { return plateNumber; }
    string getDate() const { return date; }
    string getStart() const { return startTime; }
    string getEnd() const { return endTime; }
    string getStatus() const { return status; }
    void setStatus(const string& s) { status = s; }
    void display() const {
        cout << "Reservation #" << reservationId << " | Space: " << spaceId
             << " | Plate: " << plateNumber << " | Date: " << date
             << " | " << startTime << "-" << endTime
             << " | Status: " << status << '\n';
    }
};

class ParkingSpace {
private:
    int spaceId, zoneId;
    bool priority;
    string status;
public:
    ParkingSpace(int id, int zid, bool p = false, string s = "Available")
        : spaceId(id), zoneId(zid), priority(p), status(s) {}
    int getId() const { return spaceId; }
    int getZoneId() const { return zoneId; }
    bool isPriority() const { return priority; }
    string getStatus() const { return status; }
    void setStatus(const string& s) { status = s; }
    void display() const {
        cout << "Space " << spaceId << " | Zone " << zoneId
             << " | " << (priority ? "Priority" : "Regular")
             << " | " << status << '\n';
    }
};

class ParkingZone {
private:
    int zoneId;
    string name, destination;
public:
    ParkingZone(int id, string n, string d) : zoneId(id), name(n), destination(d) {}
    int getId() const { return zoneId; }
    string getName() const { return name; }
    string getDestination() const { return destination; }
    void display() const { cout << "Zone " << zoneId << ": " << name << " (" << destination << ")\n"; }
};

class Fine {
private:
    int fineId, userId;
    string plateNumber, reason, status;
    double amount;
public:
    Fine(int id, int uid, string plate, string why, double a, string s = "Unpaid")
        : fineId(id), userId(uid), plateNumber(plate), reason(why), status(s), amount(a) {}
    int getId() const { return fineId; }
    int getUserId() const { return userId; }
    double getAmount() const { return amount; }
    string getStatus() const { return status; }
    string getPlate() const { return plateNumber; }
    string getReason() const { return reason; }
    void setStatus(const string& s) { status = s; }
    void display() const {
        cout << "Fine #" << fineId << " | Plate: " << plateNumber
             << " | Reason: " << reason << " | Amount: " << amount
             << " EGP | Status: " << status << '\n';
    }
};

class Payment {
private:
    int paymentId, fineId;
    double amount;
    string status, date;
public:
    Payment(int id, int fid, double a, string s, string d)
        : paymentId(id), fineId(fid), amount(a), status(s), date(d) {}
    int getId() const { return paymentId; }
    int getFineId() const { return fineId; }
    double getAmount() const { return amount; }
    string getStatus() const { return status; }
    string getDate() const { return date; }
    void display() const {
        cout << "Payment #" << paymentId << " | Fine #" << fineId
             << " | Amount: " << amount << " EGP | " << status
             << " | Date: " << date << '\n';
    }
};

// ========================= MVC: MODEL / CONTROLLER =========================

class ParkingSystem {
private:
    vector<shared_ptr<User>> users;
    vector<Vehicle> vehicles;
    vector<ParkingPermit> permits;
    vector<Reservation> reservations;
    vector<ParkingSpace> spaces;
    vector<ParkingZone> zones;
    vector<Fine> fines;
    vector<Payment> payments;
    int nextVehicleId = 1, nextPermitId = 1, nextReservationId = 1;
    int nextFineId = 1, nextPaymentId = 1;

    static bool timeOverlap(const string& aStart, const string& aEnd,
                            const string& bStart, const string& bEnd) {
        return aStart < bEnd && bStart < aEnd;
    }
    void loadUsers() {
        ifstream in("users.csv");
        string line;
        while (getline(in, line)) {
            stringstream ss(line); string a,b,c,d,e;
            getline(ss,a,','); getline(ss,b,','); getline(ss,c,',');
            getline(ss,d,','); getline(ss,e,',');
            if (a.empty()) continue;
            int id = stoi(a);
            if (e == "Student") users.push_back(make_shared<Student>(id,b,c,d));
            else if (e == "Faculty/Staff") users.push_back(make_shared<FacultyStaff>(id,b,c,d));
            else if (e == "Security Officer") users.push_back(make_shared<SecurityOfficer>(id,b,c,d));
            else if (e == "Parking Administrator") users.push_back(make_shared<ParkingAdministrator>(id,b,c,d));
            else if (e == "System Administrator") users.push_back(make_shared<SystemAdministrator>(id,b,c,d));
        }
    }
    void saveUsers() const {
        ofstream out("users.csv");
        for (const auto& u : users) {
            // Demo prototype only: plain-text passwords; do not use for a real system.
            string pass = "1234";
            out << u->getId() << ',' << u->getName() << ',' << u->getEmail()
                << ',' << pass << ',' << u->getRole() << '\n';
        }
    }
    void loadVehicles() {
        ifstream in("vehicles.csv"); string line;
        while (getline(in,line)) {
            stringstream ss(line); string a,b,c,d,e;
            getline(ss,a,','); getline(ss,b,','); getline(ss,c,','); getline(ss,d,','); getline(ss,e,',');
            if (a.empty()) continue;
            vehicles.emplace_back(stoi(a),stoi(b),c,d,e);
            nextVehicleId = max(nextVehicleId, stoi(a)+1);
        }
    }
    void saveVehicles() const {
        ofstream out("vehicles.csv");
        for (const auto& v : vehicles) out << v.getId() << ',' << v.getOwnerId() << ',' << v.getPlate() << ',' << v.getModel() << ',' << v.getColor() << '\n';
    }
    void loadPermits() {
        ifstream in("permits.csv"); string line;
        while (getline(in,line)) {
            stringstream ss(line); string a,b,c,d,e,f;
            getline(ss,a,','); getline(ss,b,','); getline(ss,c,','); getline(ss,d,','); getline(ss,e,','); getline(ss,f,',');
            if (a.empty()) continue;
            permits.emplace_back(stoi(a),stoi(b),c,d,e,f);
            nextPermitId = max(nextPermitId, stoi(a)+1);
        }
    }
    void savePermits() const {
        ofstream out("permits.csv");
        for (const auto& p : permits) out << p.getId() << ',' << p.getUserId() << ',' << p.getPlate() << ',' << p.getType() << ',' << p.getStatus() << ',' << p.getExpiryDate() << '\n';
    }
    void loadFines() {
        ifstream in("fines.csv"); string line;
        while (getline(in,line)) {
            stringstream ss(line); string a,b,c,d,e,f;
            getline(ss,a,','); getline(ss,b,','); getline(ss,c,','); getline(ss,d,','); getline(ss,e,','); getline(ss,f,',');
            if (a.empty()) continue;
            fines.emplace_back(stoi(a),stoi(b),c,d,stod(e),f);
            nextFineId = max(nextFineId, stoi(a)+1);
        }
    }
    void saveFines() const {
        ofstream out("fines.csv");
        for (const auto& f : fines) out << f.getId() << ',' << f.getUserId() << ',' << f.getPlate() << ',' << f.getReason() << ',' << f.getAmount() << ',' << f.getStatus() << '\n';
    }
    void saveReservations() const {
        ofstream out("reservations.csv");
        for (const auto& r : reservations) out << r.getId() << ',' << r.getUserId() << ',' << r.getSpaceId() << ',' << r.getPlate() << ',' << r.getDate() << ',' << r.getStart() << ',' << r.getEnd() << ',' << r.getStatus() << '\n';
    }
    void loadReservations() {
        ifstream in("reservations.csv"); string line;
        while (getline(in,line)) {
            stringstream ss(line); string a,b,c,d,e,f,g,h;
            getline(ss,a,','); getline(ss,b,','); getline(ss,c,','); getline(ss,d,',');
            getline(ss,e,','); getline(ss,f,','); getline(ss,g,','); getline(ss,h,',');
            if (a.empty()) continue;
            reservations.emplace_back(stoi(a),stoi(b),stoi(c),d,e,f,g,h);
            nextReservationId = max(nextReservationId, stoi(a)+1);
        }
    }
    void loadPayments() {
        ifstream in("payments.csv"); string line;
        while (getline(in,line)) {
            stringstream ss(line); string a,b,c,d,e;
            getline(ss,a,','); getline(ss,b,','); getline(ss,c,','); getline(ss,d,','); getline(ss,e,',');
            if (a.empty()) continue;
            payments.emplace_back(stoi(a),stoi(b),stod(c),d,e);
            nextPaymentId = max(nextPaymentId, stoi(a)+1);
        }
    }
    void savePayments() const {
        ofstream out("payments.csv");
        for (const auto& p : payments) out << p.getId() << ',' << p.getFineId() << ',' << p.getAmount() << ',' << p.getStatus() << ',' << p.getDate() << '\n';
    }
    bool plateHasApprovedPermit(const string& plate) const {
        for (const auto& p : permits) if (p.getPlate()==plate && p.getStatus()=="Approved") return true;
        return false;
    }
public:
    ParkingSystem() {
        loadUsers(); loadVehicles(); loadPermits(); loadReservations(); loadFines(); loadPayments();
        if (users.empty()) {
            users.push_back(make_shared<Student>(1,"Student Demo","student@cairo.edu","1234"));
            users.push_back(make_shared<FacultyStaff>(2,"Faculty Demo","faculty@cairo.edu","1234"));
            users.push_back(make_shared<SecurityOfficer>(3,"Security Demo","security@cairo.edu","1234"));
            users.push_back(make_shared<ParkingAdministrator>(4,"Parking Admin","parkingadmin@cairo.edu","1234"));
            users.push_back(make_shared<SystemAdministrator>(5,"System Admin","admin@cairo.edu","1234"));
            saveUsers();
        }
        if (spaces.empty()) {
            spaces.emplace_back(1,1,false,"Available"); spaces.emplace_back(2,1,false,"Available");
            spaces.emplace_back(3,2,true,"Available"); spaces.emplace_back(4,2,false,"Available");
            spaces.emplace_back(5,3,false,"Available");
            zones.emplace_back(1,"Zone A","Main Gate"); zones.emplace_back(2,"Zone B","Faculty Building");
            zones.emplace_back(3,"Zone C","Library");
        }
    }
    shared_ptr<User> login(int id, const string& password) const {
        for (const auto& u : users) if (u->getId()==id && u->checkPassword(password)) return u;
        return nullptr;
    }
    void listUsers() const { for (const auto& u : users) u->display(); }
    bool addVehicle(int userId, const string& plate, const string& model, const string& color) {
        if (plate.empty()) return false;
        for (const auto& v : vehicles) if (v.getPlate()==plate) return false;
        vehicles.emplace_back(nextVehicleId++,userId,plate,model,color); saveVehicles(); return true;
    }
    void listVehicles(int userId = -1) const {
        bool found=false;
        for (const auto& v : vehicles) if (userId==-1 || v.getOwnerId()==userId) { v.display(); found=true; }
        if (!found) cout << "No vehicles found.\n";
    }
    bool userOwnsPlate(int userId, const string& plate) const {
        for (const auto& v : vehicles) if (v.getOwnerId()==userId && v.getPlate()==plate) return true;
        return false;
    }
    bool requestPermit(int userId, const string& plate, const string& type, const string& expiry) {
        if (!userOwnsPlate(userId,plate)) return false;
        permits.emplace_back(nextPermitId++,userId,plate,type,"Pending",expiry); savePermits(); return true;
    }
    bool issueVisitorPermit(const Visitor& visitor, const string& expiry) {
        permits.emplace_back(nextPermitId++,0,visitor.getLicensePlate(),"Visitor","Approved",expiry);
        savePermits(); return true;
    }
    void listPermits() const {
        if (permits.empty()) cout << "No permits found.\n";
        for (const auto& p : permits) p.display();
    }
    bool updatePermit(int permitId, const string& status) {
        for (auto& p : permits) if (p.getId()==permitId && p.getStatus()=="Pending") {
            p.setStatus(status); savePermits(); return true;
        }
        return false;
    }
    bool reserveSpace(int userId, const string& plate, int spaceId,
                      const string& date, const string& start, const string& end,
                      bool priorityEligible) {
        if (!userOwnsPlate(userId,plate) || !plateHasApprovedPermit(plate)) return false;
        if (start >= end) return false;
        ParkingSpace* chosen=nullptr;
        for (auto& s : spaces) if (s.getId()==spaceId) chosen=&s;
        if (!chosen) return false;
        if (chosen->isPriority() && !priorityEligible) return false;
        for (const auto& r : reservations) {
            if (r.getSpaceId()==spaceId && r.getDate()==date && r.getStatus()=="Confirmed" &&
                timeOverlap(start,end,r.getStart(),r.getEnd())) return false;
        }
        reservations.emplace_back(nextReservationId++,userId,spaceId,plate,date,start,end,"Confirmed");
        saveReservations(); return true;
    }
    void listSpaces(bool priorityEligible) const {
        for (const auto& s : spaces) {
            if (!s.isPriority() || priorityEligible) s.display();
        }
    }
    void listReservations(int userId=-1) const {
        bool found=false;
        for (const auto& r : reservations) if (userId==-1 || r.getUserId()==userId) { r.display(); found=true; }
        if (!found) cout << "No reservations found.\n";
    }
    void expireReservations(const string& date, const string& currentTime) {
        bool changed=false;
        for (auto& r : reservations) {
            if (r.getStatus()=="Confirmed" && (r.getDate()<date || (r.getDate()==date && r.getEnd()<=currentTime))) {
                r.setStatus("Expired");
                cout << "Notification: Reservation #" << r.getId() << " has expired.\n";
                changed=true;
            }
        }
        if (changed) saveReservations();
    }
    bool recordEntryExit(const string& plate, const string& action) {
        if (action=="Entry" && !plateHasApprovedPermit(plate)) return false;
        ofstream out("entry_exit.csv", ios::app);
        out << plate << ',' << action << ",Recorded manually by Security Officer\n";
        return true;
    }
    bool verifyPermit(const string& plate) const {
        for (const auto& p : permits) if (p.getPlate()==plate && p.getStatus()=="Approved") return true;
        return false;
    }
    void recordViolation(int userId, const string& plate, const string& reason, double amount) {
        fines.emplace_back(nextFineId++,userId,plate,reason,amount,"Unpaid"); saveFines();
        cout << "Violation recorded and fine created.\n";
    }
    void listFines(int userId=-1) const {
        bool found=false;
        for (const auto& f : fines) if (userId==-1 || f.getUserId()==userId) { f.display(); found=true; }
        if (!found) cout << "No fines found.\n";
    }
    bool payFine(int fineId, bool gatewayAccepts) {
        for (auto& f : fines) if (f.getId()==fineId && f.getStatus()=="Unpaid") {
            if (!gatewayAccepts) { cout << "Payment failed. Fine remains Unpaid.\n"; return false; }
            f.setStatus("Paid");
            payments.emplace_back(nextPaymentId++,fineId,f.getAmount(),"Successful","Demo receipt");
            saveFines(); savePayments();
            cout << "Payment successful. Receipt issued.\n"; return true;
        }
        return false;
    }
    void listPayments() const { for (const auto& p : payments) p.display(); }
    void peakReport() const {
        ifstream in("entry_exit.csv"); string line; int entries=0, exits=0;
        while (getline(in,line)) { if (line.find(",Entry,")!=string::npos) entries++; if (line.find(",Exit,")!=string::npos) exits++; }
        cout << "Entry records: " << entries << " | Exit records: " << exits << '\n';
        cout << "Note: This prototype counts recorded movements; it does not calculate live traffic analytics.\n";
    }
};

// ========================= VIEW =========================

class ConsoleView {
public:
    static void line() { cout << "\n---------------------------------------------\n"; }
    static void welcome() {
        line(); cout << "       SMART CAMPUS PARKING SYSTEM\n";
        cout << "                  SCPP MS\n"; line();
    }
    static void pause() {
        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
};

// ========================= APPLICATION =========================
#ifndef SCPP_MS_TEST
int main() {
    ParkingSystem system;
    ConsoleView::welcome();
    while (true) {
        cout << "1. Login\n0. Exit\nChoice: ";
        int choice; if (!(cin >> choice)) return 0;
        if (choice==0) break;
        if (choice!=1) { cout << "Invalid choice.\n"; continue; }
        int id; string password;
        cout << "User ID: "; cin >> id;
        cout << "Password: "; cin >> password;
        shared_ptr<User> user = system.login(id,password);
        if (!user) { cout << "Incorrect ID or password.\n"; continue; }
        cout << "\nWelcome " << user->getName() << " - " << user->dashboardName() << "\n";
        bool loggedIn=true;
        while (loggedIn) {
            cout << "\n1. Register Vehicle\n2. View My Vehicles\n3. Request Parking Permit\n"
                 << "4. View Permits\n5. Reserve Parking Space\n6. View Parking Spaces\n"
                 << "7. View My Reservations\n8. Expire Reservations (enter current date/time)\n"
                 << "9. View/Pay My Fines\n10. Logout\n";
            if (user->getRole()=="Security Officer")
                cout << "11. Verify Permit\n12. Record Entry/Exit\n13. Record Violation\n";
            if (user->getRole()=="Parking Administrator" || user->getRole()=="System Administrator")
                cout << "14. Approve/Reject Permit\n15. View All Records\n16. Peak Report\n";
            if (user->getRole()=="Security Officer") cout << "17. Issue Visitor Permit\n";
            cout << "Choice: "; cin >> choice;
            if (choice==1) {
                string plate,model,color; cout << "Plate number: "; cin >> plate;
                cout << "Vehicle model: "; cin >> model; cout << "Color: "; cin >> color;
                cout << (system.addVehicle(user->getId(),plate,model,color) ? "Vehicle registered successfully.\n" : "Registration rejected: duplicate/invalid plate.\n");
            } else if (choice==2) system.listVehicles(user->getId());
            else if (choice==3) {
                string plate,type,expiry; cout << "Plate number: "; cin >> plate;
                cout << "Permit type (Regular/Priority): "; cin >> type;
                cout << "Expiry date (YYYY-MM-DD): "; cin >> expiry;
                cout << (system.requestPermit(user->getId(),plate,type,expiry) ? "Permit request submitted as Pending.\n" : "Request rejected: register the vehicle first.\n");
            } else if (choice==4) system.listPermits();
            else if (choice==5) {
                string plate,date,start,end; int sid;
                cout << "Vehicle plate: "; cin >> plate; cout << "Date (YYYY-MM-DD): "; cin >> date;
                cout << "Start time (HH:MM): "; cin >> start; cout << "End time (HH:MM): "; cin >> end;
                cout << "Available spaces:\n"; system.listSpaces(user->canUsePriorityParking());
                cout << "Space ID: "; cin >> sid;
                cout << (system.reserveSpace(user->getId(),plate,sid,date,start,end,user->canUsePriorityParking()) ? "Reservation confirmed.\n" : "Reservation rejected: check permit, vehicle, priority eligibility or time overlap.\n");
            } else if (choice==6) system.listSpaces(user->canUsePriorityParking());
            else if (choice==7) system.listReservations(user->getId());
            else if (choice==8) {
                string date,time; cout << "Current date (YYYY-MM-DD): "; cin >> date;
                cout << "Current time (HH:MM): "; cin >> time; system.expireReservations(date,time);
            } else if (choice==9) {
                system.listFines(user->getId()); cout << "Enter Fine ID to pay (0 to cancel): "; int fid; cin >> fid;
                if (fid!=0) { int ok; cout << "Simulate gateway: 1=Success, 0=Fail: "; cin >> ok;
                    cout << (system.payFine(fid,ok==1) ? "Done.\n" : "Payment not completed.\n"); }
            } else if (choice==10) loggedIn=false;
            else if (choice==11 && user->getRole()=="Security Officer") {
                string plate; cout << "Enter plate number: "; cin >> plate;
                cout << (system.verifyPermit(plate) ? "Permit is VALID.\n" : "Permit is INVALID. Violation alert!\n");
            } else if (choice==12 && user->getRole()=="Security Officer") {
                string plate,action; cout << "Plate number: "; cin >> plate;
                cout << "Action (Entry/Exit): "; cin >> action;
                cout << (system.recordEntryExit(plate,action) ? "Movement recorded.\n" : "Entry rejected: no approved permit.\n");
            } else if (choice==13 && user->getRole()=="Security Officer") {
                int uid; string plate,reason; double amount;
                cout << "User ID (0 if visitor/unknown): "; cin >> uid;
                cout << "Plate: "; cin >> plate; cout << "Reason (one_word): "; cin >> reason;
                cout << "Fine amount: "; cin >> amount;
                system.recordViolation(uid,plate,reason,amount);
            } else if (choice==14 && (user->getRole()=="Parking Administrator" || user->getRole()=="System Administrator")) {
                int pid; string status; cout << "Permit ID: "; cin >> pid;
                cout << "New status (Approved/Rejected): "; cin >> status;
                if (status!="Approved" && status!="Rejected") cout << "Invalid status.\n";
                else cout << (system.updatePermit(pid,status) ? "Permit updated.\n" : "Permit not found or not Pending.\n");
            } else if (choice==15 && (user->getRole()=="Parking Administrator" || user->getRole()=="System Administrator")) {
                cout << "Vehicles:\n"; system.listVehicles(); cout << "Permits:\n"; system.listPermits();
                cout << "Reservations:\n"; system.listReservations(); cout << "Fines:\n"; system.listFines();
            } else if (choice==16 && (user->getRole()=="Parking Administrator" || user->getRole()=="System Administrator")) system.peakReport();
            else if (choice==17 && user->getRole()=="Security Officer") {
                string name,phone,plate,expiry;
                cout << "Visitor name: "; cin >> name; cout << "Phone: "; cin >> phone;
                cout << "Vehicle plate: "; cin >> plate; cout << "Expiry date (YYYY-MM-DD): "; cin >> expiry;
                Visitor visitor(name,phone,plate); system.issueVisitorPermit(visitor,expiry);
                cout << "Visitor temporary permit issued.\n";
            } else cout << "Invalid choice or you do not have permission.\n";
        }
    }

    cout << "Thank you for using CSPP MS.\n";
    return 0;
}
#endif

