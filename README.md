# Smart Campus Parking Management System (SCPP MS)

## Project Overview
The Smart Campus Parking Management System is a C++ console-based application designed to manage university parking operations efficiently.

The system allows users to register vehicles, request parking permits, reserve parking spaces, manage fines, and monitor parking activities based on user roles.

## Features

- **User Authentication:** Login system with role-based access.
- **Vehicle Management:** Register and view vehicles.
- **Parking Permit Management:** Request, approve, and reject parking permits.
- **Parking Reservations:** Reserve available parking spaces and prevent overlapping reservations.
- **Priority Parking:** Special parking access for eligible faculty and staff.
- **Security Management:** Verify permits and record vehicle entry and exit.
- **Visitor Management:** Issue temporary visitor parking permits.
- **Fine Management:** Record violations, view fines, and simulate fine payments.
- **Reports:** View parking records and entry/exit reports.

## User Roles

- Student
- Faculty/Staff
- Security Officer
- Parking Administrator
- System Administrator

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- File Handling (CSV)
- Standard Template Library (STL)
- Model-View-Controller (MVC) structure

## Data Storage

The application uses CSV files to store system data, including:

- users.csv
- vehicles.csv
- permits.csv
- reservations.csv
- fines.csv
- payments.csv
- entry_exit.csv

## How to Run

1. Download or clone the repository.
2. Open the project using a C++ compiler.
3. Compile the source file:

```bash
g++ -std=c++17 SCPP_MS.cpp -o parking_system
```

4. Run the application:

```bash
./parking_system
```

## Important Note

This project is a prototype for educational purposes. Passwords are stored in plain text, and payment processing is simulated rather than connected to a real payment gateway.

## Project Type

University Software Engineering Project.


## Demo accounts

| Role | ID | Password |
|---|---:|---|
| Student | 1 | 1234 |
| Faculty/Staff | 2 | 1234 |
| Security Officer | 3 | 1234 |
| Parking Administrator | 4 | 1234 |
| System Administrator | 5 | 1234 |

These are test credentials only, not real campus accounts.

# Limitations
- Fine payment is simulated; no real payment gateway is connected.
- Permit verification is manual, not camera/ANPR based.
- Reservation expiration is triggered through the program's expiration option; it is not a background service.
- Parking spaces and zones are currently initialized in memory rather than persisted.

