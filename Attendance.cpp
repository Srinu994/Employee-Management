#include "Attendance.h"

// Constructors
Attendance::Attendance() {
    employeeId = 0;
    date = "";
    status = "";
}

Attendance::Attendance(int empId, std::string date, std::string status) {
    this->employeeId = empId;
    this->date = date;
    this->status = status;
}

// Getters
int Attendance::getEmployeeId() const {
    return employeeId;
}

std::string Attendance::getDate() const {
    return date;
}

std::string Attendance::getStatus() const {
    return status;
}

// Setters
void Attendance::setEmployeeId(int empId) {
    employeeId = empId;
}

void Attendance::setDate(std::string date) {
    this->date = date;
}

void Attendance::setStatus(std::string status) {
    this->status = status;
}

// Display methods
void Attendance::display() const {
    std::cout << "Date: " << date << " | Status: " << status << std::endl;
} 