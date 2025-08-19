#ifndef EMPLOYEE_MANAGER_H
#define EMPLOYEE_MANAGER_H

#include "Employee.h"
#include "Attendance.h"
#include <vector>
#include <map>
#include <string>

class EmployeeManager {
private:
    std::vector<Employee> employees;
    std::map<int, Employee> employeeMap; // For quick lookup by ID
    std::vector<std::string> departments;
    std::vector<Attendance> attendanceRecords;
    int nextEmployeeId;

public:
    EmployeeManager();
    
    // Employee Management
    void addEmployee(std::string firstName, std::string lastName, std::string email,
                    std::string phone, std::string department, std::string hireDate, double salary);
    void viewEmployee(int employeeId);
    void updateEmployee(int employeeId);
    void deleteEmployee(int employeeId);
    void listAllEmployees();
    void searchEmployees();
    
    // Department Management
    void addDepartment(std::string departmentName);
    void viewAllDepartments();
    void assignEmployeeToDepartment(int employeeId, std::string department);
    void viewEmployeesByDepartment(std::string department);
    
    // Attendance Management
    void markAttendance(int employeeId, std::string date, std::string status);
    void viewEmployeeAttendance(int employeeId, std::string month);
    void viewMonthlyAttendanceReport(std::string month);
    
    // Reports
    void generateDepartmentReport();
    void generateSalaryReport();
    void generateAttendanceSummary();
    
    // Utility functions
    bool employeeExists(int employeeId);
    bool departmentExists(std::string department);
    Employee* findEmployee(int employeeId);
    std::string getCurrentMonth();
    void displayMenu();
    void run();
    
private:
    void employeeManagementMenu();
    void departmentManagementMenu();
    void attendanceManagementMenu();
    void reportsMenu();
    std::string getInput(std::string prompt);
    int getIntInput(std::string prompt);
    double getDoubleInput(std::string prompt);
};

#endif 