# GYM Management System

A console-based Gym Management System developed in **C++** using
**Object-Oriented Programming (OOP)** and **File Handling**. The project
is designed to manage common gym operations through a menu-driven
interface.

## Features

1.  Member Management
2.  Trainer Management
3.  Membership Management
4.  Attendance Management
5.  Payment Management
6.  Workout Schedule Management
7.  Equipment Management
8.  Diet Plan & Nutrition Management
9.  Search Information
10. Generate Reports
11. Notification Management
12. Dashboard
13. Admin & Account Management

## Technologies

-   C++
-   OOP concepts
-   File handling for persistent data storage
-   C++17
-   MinGW GCC compiler
-   Visual Studio Code (recommended editor)

## Project Structure

``` text
GYM_MANAGEMENT_SYSTEM_Phase1/
├── main.cpp
├── include/
│   ├── Admin.h
│   ├── AdminManager.h
│   ├── Dashboard.h
│   ├── DashboardManager.h
│   └── ... (other model and manager header files)
├── src/
│   └── ... (implementation .cpp files)
├── data/
│   └── admins.txt
├── output/
└── README.md
```

The `include` folder contains header files, `src` contains
implementation files, and `data` stores records created by the system.
The exact data files present in `data` can change as the application is
used.

## Requirements

-   Windows
-   MinGW-w64 with `g++`
-   C++17 support
-   PowerShell or another terminal

## Build Instructions

Open PowerShell or the VS Code terminal in the project root directory.
Run:

``` powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/*.cpp -o gym.exe
```

If compilation succeeds, the executable `gym.exe` will be created in the
project root.

## Run the System

``` powershell
.\gym.exe
```

The system asks for Admin login before displaying the main menu.

## Demo Admin Account

The current demo account is:

  Field      Value
  ---------- -------------
  Admin ID   `A0001`
  Username   `admin`
  Password   `Admin@123`

**Important:** Change the demo password before using the application
with real or sensitive data. The current educational implementation
stores passwords as plain text and should not be used as-is for
production.

## Data Storage

The application stores information in text files under the `data/`
directory. Records are maintained by the relevant management modules.
Admin account records are stored in:

``` text
data/admins.txt
```

Admin login history is stored in:

``` text
data/admin_login_history.txt
```

Other data files may be created automatically when the related features
are used.

To prepare a fresh test environment, back up any records you need before
clearing generated data files. Keep `admins.txt` if you want to retain
the Admin account.

## Notes and Limitations

-   This is an educational console-based project.
-   Some report and dashboard functions use simplified file-record
    summaries; verify calculations before relying on them for business
    decisions.
-   Notification reminder functions are basic notification creation
    features and do not necessarily perform automatic due-date
    validation.
-   Password storage and account recovery are simplified and are not
    production-grade security mechanisms.
-   Compiler warnings about unused helper functions may appear. Warnings
    are not the same as compilation errors, but should be reviewed
    during future maintenance.

## Future Improvements

-   Hash passwords securely and implement verified account recovery.
-   Add stronger input validation and error handling.
-   Improve report calculations using validated dates and amounts.
-   Add automated tests for all management modules.
-   Add backups, audit logging, and stronger access control.

## Author

**Project:** GYM Management System\
**Language:** C++\
**Project Type:** Console-based OOP and File Handling application


## if not compile type in terminal 
"dir"
then type 
"cd" 
then copy the file and past cd <file name> 
then "g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/*.cpp -o gym.exe"
now 
"./gym.exe"
