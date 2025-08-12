# Hostel Management System

A comprehensive **Hostel Management System** built in C++ that demonstrates advanced Object-Oriented Programming concepts while providing complete hostel administration functionality.

## 🚀 Features

### Student Management
- Add new students with complete personal information
- Display all registered students in tabular format
- Search students by ID
- Track student status (Active/Inactive)

### Room Management
- Multiple room types (Single, Double, Shared)
- Real-time room allocation and deallocation
- Occupancy tracking and availability status
- Automatic room capacity management

### Payment System
- Record payments with multiple payment methods
- **Duplicate payment prevention** - Prevents multiple payments for same room
- Payment history tracking
- Payment status verification
- Automatic rent calculation based on room type

### Data Persistence
- File-based data storage (students.txt, rooms.txt, payments.txt)
- Automatic save/load functionality
- Data preservation between sessions

### Reports & Analytics
- Hostel occupancy rates
- Revenue tracking
- Student and room statistics

## OOP Concepts Demonstrated

| Concept | Implementation |
|---------|----------------|
| **Inheritance** | `Student` class inherits from `Person` base class |
| **Encapsulation** | Private data members with public getter/setter methods |
| **Polymorphism** | Virtual `displayInfo()` method with method overriding |
| **Abstraction** | Clean interfaces hiding implementation complexity |
| **Composition** | `HostelManagementSystem` contains vectors of objects |

## Technical Stack

- **Language:** C++11 or higher
- **Libraries:** Standard C++ libraries (iostream, fstream, vector, algorithm)
- **Storage:** File-based persistence
- **Interface:** Interactive console-based menu system


