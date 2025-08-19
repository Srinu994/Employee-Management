#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <string>
#include <iostream>

class Employee {
private:
    int employeeId;
    std::string firstName;
    std::string lastName;
    std::string email;
    std::string phone;
    std::string department;
    std::string hireDate;
    double salary;

public:
    // Constructors
    Employee();
    Employee(int id, std::string fName, std::string lName, std::string email, 
             std::string phone, std::string dept, std::string hireDate, double salary);

    // Getters
    int getEmployeeId() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getFullName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    std::string getDepartment() const;
    std::string getHireDate() const;
    double getSalary() const;

    // Setters
    void setFirstName(std::string fName);
    void setLastName(std::string lName);
    void setEmail(std::string email);
    void setPhone(std::string phone);
    void setDepartment(std::string dept);
    void setHireDate(std::string hireDate);
    void setSalary(double salary);

    // Display methods
    void display() const;
    void displayBrief() const;
};

#endif 