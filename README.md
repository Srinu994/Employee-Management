# Employee Management System

A console-based Employee Management System built in C++ that allows you to manage employees, departments, and track attendance.

## Features

### Employee Management
- Add new employees
- View employee details
- Update employee information
- Delete employees
- List all employees
- Search employees by ID, name, or department

### Department Management
- Add new departments
- View all departments
- Assign employees to departments
- View employees by department

### Attendance Management
- Mark daily attendance (Present/Absent/Late)
- View individual employee attendance
- Generate monthly attendance reports

### Reports
- Department reports with employee count and average salary
- Salary reports with statistics
- Attendance summary reports

## Employee Data Fields
- Employee ID (auto-generated)
- First Name
- Last Name
- Email
- Phone
- Department
- Hire Date
- Salary

## Compilation

### Using Makefile (Recommended)
```bash
make
```

### Manual Compilation
```bash
g++ -std=c++11 -Wall -Wextra main.cpp Employee.cpp Attendance.cpp EmployeeManager.cpp -o ems
```

## Running the Application

```bash
./ems
```

Or using make:
```bash
make run
```

## Usage

1. **Main Menu**: Choose from 5 main options
2. **Employee Management**: Add, view, update, delete, list, or search employees
3. **Department Management**: Manage departments and assign employees
4. **Attendance Management**: Mark and view attendance records
5. **Reports**: Generate various reports

## Data Storage

- All data is stored in memory using STL containers
- Data is lost when the program exits
- No file I/O operations

## Default Departments

The system comes with these default departments:
- IT
- HR
- Finance
- Marketing
- Operations

## Date Format

- Use YYYY-MM-DD format for dates (e.g., 2024-01-15)
- Use YYYY-MM format for months (e.g., 2024-01)

## Attendance Status

- **Present**: Employee was present
- **Absent**: Employee was absent
- **Late**: Employee was late

## Example Usage

1. Add an employee:
   - Choose "Employee Management" → "Add Employee"
   - Enter employee details

2. Mark attendance:
   - Choose "Attendance Management" → "Mark Daily Attendance"
   - Enter Employee ID, date, and status

3. Generate reports:
   - Choose "Reports" → Select report type

## Cleaning

To clean compiled files:
```bash
make clean
``` 