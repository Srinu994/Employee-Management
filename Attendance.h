#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <string>
#include <iostream>

class Attendance {
private:
    int employeeId;
    std::string date;
    std::string status; // "Present", "Absent", "Late"

public:
    // Constructors
    Attendance();
    Attendance(int empId, std::string date, std::string status);

    // Getters
    int getEmployeeId() const;
    std::string getDate() const;
    std::string getStatus() const;

    // Setters
    void setEmployeeId(int empId);
    void setDate(std::string date);
    void setStatus(std::string status);

    // Display methods
    void display() const;
};

#endif 