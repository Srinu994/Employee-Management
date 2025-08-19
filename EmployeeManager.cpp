#include "EmployeeManager.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <ctime>

EmployeeManager::EmployeeManager() {
    nextEmployeeId = 1;
    
    // Add some default departments
    departments.push_back("IT");
    departments.push_back("HR");
    departments.push_back("Finance");
    departments.push_back("Marketing");
    departments.push_back("Operations");
}

// Employee Management Methods
void EmployeeManager::addEmployee(std::string firstName, std::string lastName, std::string email,
                                 std::string phone, std::string department, std::string hireDate, double salary) {
    Employee emp(nextEmployeeId, firstName, lastName, email, phone, department, hireDate, salary);
    employees.push_back(emp);
    employeeMap[nextEmployeeId] = emp;
    nextEmployeeId++;
    std::cout << "Employee added successfully with ID: " << (nextEmployeeId - 1) << std::endl;
}

void EmployeeManager::viewEmployee(int employeeId) {
    if (employeeExists(employeeId)) {
        employeeMap[employeeId].display();
    } else {
        std::cout << "Employee with ID " << employeeId << " not found!" << std::endl;
    }
}

void EmployeeManager::updateEmployee(int employeeId) {
    if (!employeeExists(employeeId)) {
        std::cout << "Employee with ID " << employeeId << " not found!" << std::endl;
        return;
    }
    
    Employee* emp = findEmployee(employeeId);
    std::cout << "Current employee details:" << std::endl;
    emp->display();
    
    std::cout << "\nEnter new details (press Enter to keep current value):" << std::endl;
    
    std::string input = getInput("First Name (" + emp->getFirstName() + "): ");
    if (!input.empty()) emp->setFirstName(input);
    
    input = getInput("Last Name (" + emp->getLastName() + "): ");
    if (!input.empty()) emp->setLastName(input);
    
    input = getInput("Email (" + emp->getEmail() + "): ");
    if (!input.empty()) emp->setEmail(input);
    
    input = getInput("Phone (" + emp->getPhone() + "): ");
    if (!input.empty()) emp->setPhone(input);
    
    input = getInput("Department (" + emp->getDepartment() + "): ");
    if (!input.empty()) emp->setDepartment(input);
    
    input = getInput("Hire Date (" + emp->getHireDate() + "): ");
    if (!input.empty()) emp->setHireDate(input);
    
    double salary = getDoubleInput("Salary (" + std::to_string(emp->getSalary()) + "): ");
    if (salary > 0) emp->setSalary(salary);
    
    // Update the map
    employeeMap[employeeId] = *emp;
    
    std::cout << "Employee updated successfully!" << std::endl;
}

void EmployeeManager::deleteEmployee(int employeeId) {
    if (!employeeExists(employeeId)) {
        std::cout << "Employee with ID " << employeeId << " not found!" << std::endl;
        return;
    }
    
    std::string confirm = getInput("Are you sure you want to delete this employee? (yes/no): ");
    if (confirm == "yes" || confirm == "y") {
        employees.erase(std::remove_if(employees.begin(), employees.end(),
                                      [employeeId](const Employee& emp) { return emp.getEmployeeId() == employeeId; }),
                       employees.end());
        employeeMap.erase(employeeId);
        std::cout << "Employee deleted successfully!" << std::endl;
    } else {
        std::cout << "Deletion cancelled." << std::endl;
    }
}

void EmployeeManager::listAllEmployees() {
    if (employees.empty()) {
        std::cout << "No employees found!" << std::endl;
        return;
    }
    
    std::cout << "\n=== ALL EMPLOYEES ===" << std::endl;
    for (const auto& emp : employees) {
        emp.displayBrief();
    }
    std::cout << "=====================\n" << std::endl;
}

void EmployeeManager::searchEmployees() {
    std::cout << "Search by:" << std::endl;
    std::cout << "1. Employee ID" << std::endl;
    std::cout << "2. Name" << std::endl;
    std::cout << "3. Department" << std::endl;
    
    int choice = getIntInput("Enter your choice: ");
    
    switch (choice) {
        case 1: {
            int id = getIntInput("Enter Employee ID: ");
            viewEmployee(id);
            break;
        }
        case 2: {
            std::string name = getInput("Enter name to search: ");
            std::cout << "\n=== SEARCH RESULTS ===" << std::endl;
            bool found = false;
            for (const auto& emp : employees) {
                if (emp.getFirstName().find(name) != std::string::npos ||
                    emp.getLastName().find(name) != std::string::npos) {
                    emp.displayBrief();
                    found = true;
                }
            }
            if (!found) std::cout << "No employees found with that name." << std::endl;
            std::cout << "=====================\n" << std::endl;
            break;
        }
        case 3: {
            std::string dept = getInput("Enter department: ");
            viewEmployeesByDepartment(dept);
            break;
        }
        default:
            std::cout << "Invalid choice!" << std::endl;
    }
}

// Department Management Methods
void EmployeeManager::addDepartment(std::string departmentName) {
    if (departmentExists(departmentName)) {
        std::cout << "Department already exists!" << std::endl;
        return;
    }
    departments.push_back(departmentName);
    std::cout << "Department '" << departmentName << "' added successfully!" << std::endl;
}

void EmployeeManager::viewAllDepartments() {
    std::cout << "\n=== ALL DEPARTMENTS ===" << std::endl;
    for (const auto& dept : departments) {
        std::cout << "- " << dept << std::endl;
    }
    std::cout << "======================\n" << std::endl;
}

void EmployeeManager::assignEmployeeToDepartment(int employeeId, std::string department) {
    if (!employeeExists(employeeId)) {
        std::cout << "Employee not found!" << std::endl;
        return;
    }
    if (!departmentExists(department)) {
        std::cout << "Department not found!" << std::endl;
        return;
    }
    
    Employee* emp = findEmployee(employeeId);
    emp->setDepartment(department);
    employeeMap[employeeId] = *emp;
    std::cout << "Employee assigned to department successfully!" << std::endl;
}

void EmployeeManager::viewEmployeesByDepartment(std::string department) {
    std::cout << "\n=== EMPLOYEES IN " << department << " ===" << std::endl;
    bool found = false;
    for (const auto& emp : employees) {
        if (emp.getDepartment() == department) {
            emp.displayBrief();
            found = true;
        }
    }
    if (!found) std::cout << "No employees found in this department." << std::endl;
    std::cout << "==========================\n" << std::endl;
}

// Attendance Management Methods
void EmployeeManager::markAttendance(int employeeId, std::string date, std::string status) {
    if (!employeeExists(employeeId)) {
        std::cout << "Employee not found!" << std::endl;
        return;
    }
    
    // Check if attendance already exists for this employee and date
    for (auto& record : attendanceRecords) {
        if (record.getEmployeeId() == employeeId && record.getDate() == date) {
            record.setStatus(status);
            std::cout << "Attendance updated successfully!" << std::endl;
            return;
        }
    }
    
    // Add new attendance record
    Attendance att(employeeId, date, status);
    attendanceRecords.push_back(att);
    std::cout << "Attendance marked successfully!" << std::endl;
}

void EmployeeManager::viewEmployeeAttendance(int employeeId, std::string month) {
    if (!employeeExists(employeeId)) {
        std::cout << "Employee not found!" << std::endl;
        return;
    }
    
    Employee* emp = findEmployee(employeeId);
    std::cout << "\n=== ATTENDANCE FOR " << emp->getFullName() << " (" << month << ") ===" << std::endl;
    
    bool found = false;
    int present = 0, absent = 0, late = 0;
    
    for (const auto& record : attendanceRecords) {
        if (record.getEmployeeId() == employeeId && 
            record.getDate().substr(0, 7) == month) {
            record.display();
            if (record.getStatus() == "Present") present++;
            else if (record.getStatus() == "Absent") absent++;
            else if (record.getStatus() == "Late") late++;
            found = true;
        }
    }
    
    if (found) {
        int total = present + absent + late;
        double attendanceRate = (double)(present + late) / total * 100;
        std::cout << "\nSummary: Present=" << present << ", Absent=" << absent 
                  << ", Late=" << late << ", Attendance Rate=" << std::fixed 
                  << std::setprecision(1) << attendanceRate << "%" << std::endl;
    } else {
        std::cout << "No attendance records found for this month." << std::endl;
    }
    std::cout << "==========================================\n" << std::endl;
}

void EmployeeManager::viewMonthlyAttendanceReport(std::string month) {
    std::cout << "\n=== MONTHLY ATTENDANCE REPORT (" << month << ") ===" << std::endl;
    
    std::map<int, int> presentCount, absentCount, lateCount;
    
    for (const auto& record : attendanceRecords) {
        if (record.getDate().substr(0, 7) == month) {
            int empId = record.getEmployeeId();
            if (record.getStatus() == "Present") presentCount[empId]++;
            else if (record.getStatus() == "Absent") absentCount[empId]++;
            else if (record.getStatus() == "Late") lateCount[empId]++;
        }
    }
    
    for (const auto& emp : employees) {
        int empId = emp.getEmployeeId();
        int present = presentCount[empId];
        int absent = absentCount[empId];
        int late = lateCount[empId];
        int total = present + absent + late;
        
        if (total > 0) {
            double rate = (double)(present + late) / total * 100;
            std::cout << emp.getFullName() << " (" << emp.getDepartment() << "): "
                      << "Present=" << present << ", Absent=" << absent << ", Late=" << late
                      << ", Rate=" << std::fixed << std::setprecision(1) << rate << "%" << std::endl;
        }
    }
    std::cout << "==========================================\n" << std::endl;
}

// Reports Methods
void EmployeeManager::generateDepartmentReport() {
    std::cout << "\n=== DEPARTMENT REPORT ===" << std::endl;
    
    std::map<std::string, int> deptCount;
    std::map<std::string, double> deptSalary;
    
    for (const auto& emp : employees) {
        std::string dept = emp.getDepartment();
        deptCount[dept]++;
        deptSalary[dept] += emp.getSalary();
    }
    
    for (const auto& dept : departments) {
        if (deptCount.find(dept) != deptCount.end()) {
            int count = deptCount[dept];
            double avgSalary = deptSalary[dept] / count;
            std::cout << dept << ": " << count << " employees, Avg Salary: $" 
                      << std::fixed << std::setprecision(2) << avgSalary << std::endl;
        } else {
            std::cout << dept << ": 0 employees" << std::endl;
        }
    }
    std::cout << "========================\n" << std::endl;
}

void EmployeeManager::generateSalaryReport() {
    std::cout << "\n=== SALARY REPORT ===" << std::endl;
    
    if (employees.empty()) {
        std::cout << "No employees found!" << std::endl;
        return;
    }
    
    double totalSalary = 0;
    double minSalary = employees[0].getSalary();
    double maxSalary = employees[0].getSalary();
    
    for (const auto& emp : employees) {
        double salary = emp.getSalary();
        totalSalary += salary;
        if (salary < minSalary) minSalary = salary;
        if (salary > maxSalary) maxSalary = salary;
    }
    
    double avgSalary = totalSalary / employees.size();
    
    std::cout << "Total Employees: " << employees.size() << std::endl;
    std::cout << "Total Salary: $" << std::fixed << std::setprecision(2) << totalSalary << std::endl;
    std::cout << "Average Salary: $" << std::fixed << std::setprecision(2) << avgSalary << std::endl;
    std::cout << "Minimum Salary: $" << std::fixed << std::setprecision(2) << minSalary << std::endl;
    std::cout << "Maximum Salary: $" << std::fixed << std::setprecision(2) << maxSalary << std::endl;
    std::cout << "====================\n" << std::endl;
}

void EmployeeManager::generateAttendanceSummary() {
    std::cout << "\n=== ATTENDANCE SUMMARY ===" << std::endl;
    
    std::map<std::string, int> statusCount;
    
    for (const auto& record : attendanceRecords) {
        statusCount[record.getStatus()]++;
    }
    
    int total = 0;
    for (const auto& pair : statusCount) {
        total += pair.second;
    }
    
    if (total > 0) {
        for (const auto& pair : statusCount) {
            double percentage = (double)pair.second / total * 100;
            std::cout << pair.first << ": " << pair.second << " (" 
                      << std::fixed << std::setprecision(1) << percentage << "%)" << std::endl;
        }
    } else {
        std::cout << "No attendance records found." << std::endl;
    }
    std::cout << "========================\n" << std::endl;
}

// Utility Methods
bool EmployeeManager::employeeExists(int employeeId) {
    return employeeMap.find(employeeId) != employeeMap.end();
}

bool EmployeeManager::departmentExists(std::string department) {
    return std::find(departments.begin(), departments.end(), department) != departments.end();
}

Employee* EmployeeManager::findEmployee(int employeeId) {
    for (auto& emp : employees) {
        if (emp.getEmployeeId() == employeeId) {
            return &emp;
        }
    }
    return nullptr;
}

std::string EmployeeManager::getCurrentMonth() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[8];
    sprintf(buffer, "%04d-%02d", 1900 + ltm->tm_year, 1 + ltm->tm_mon);
    return std::string(buffer);
}

std::string EmployeeManager::getInput(std::string prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

int EmployeeManager::getIntInput(std::string prompt) {
    std::string input = getInput(prompt);
    try {
        return std::stoi(input);
    } catch (...) {
        return 0;
    }
}

double EmployeeManager::getDoubleInput(std::string prompt) {
    std::string input = getInput(prompt);
    try {
        return std::stod(input);
    } catch (...) {
        return 0.0;
    }
}

// Menu Methods
void EmployeeManager::displayMenu() {
    std::cout << "\n=== EMPLOYEE MANAGEMENT SYSTEM ===" << std::endl;
    std::cout << "1. Employee Management" << std::endl;
    std::cout << "2. Department Management" << std::endl;
    std::cout << "3. Attendance Management" << std::endl;
    std::cout << "4. Reports" << std::endl;
    std::cout << "5. Exit" << std::endl;
    std::cout << "=================================" << std::endl;
}

void EmployeeManager::employeeManagementMenu() {
    while (true) {
        std::cout << "\n=== EMPLOYEE MANAGEMENT ===" << std::endl;
        std::cout << "1. Add Employee" << std::endl;
        std::cout << "2. View Employee" << std::endl;
        std::cout << "3. Update Employee" << std::endl;
        std::cout << "4. Delete Employee" << std::endl;
        std::cout << "5. List All Employees" << std::endl;
        std::cout << "6. Search Employees" << std::endl;
        std::cout << "7. Back to Main Menu" << std::endl;
        std::cout << "===========================" << std::endl;
        
        int choice = getIntInput("Enter your choice: ");
        
        switch (choice) {
            case 1: {
                std::string firstName = getInput("Enter First Name: ");
                std::string lastName = getInput("Enter Last Name: ");
                std::string email = getInput("Enter Email: ");
                std::string phone = getInput("Enter Phone: ");
                std::string department = getInput("Enter Department: ");
                std::string hireDate = getInput("Enter Hire Date (YYYY-MM-DD): ");
                double salary = getDoubleInput("Enter Salary: ");
                
                addEmployee(firstName, lastName, email, phone, department, hireDate, salary);
                break;
            }
            case 2: {
                int id = getIntInput("Enter Employee ID: ");
                viewEmployee(id);
                break;
            }
            case 3: {
                int id = getIntInput("Enter Employee ID: ");
                updateEmployee(id);
                break;
            }
            case 4: {
                int id = getIntInput("Enter Employee ID: ");
                deleteEmployee(id);
                break;
            }
            case 5: {
                listAllEmployees();
                break;
            }
            case 6: {
                searchEmployees();
                break;
            }
            case 7: {
                return;
            }
            default: {
                std::cout << "Invalid choice! Please try again." << std::endl;
            }
        }
    }
}

void EmployeeManager::departmentManagementMenu() {
    while (true) {
        std::cout << "\n=== DEPARTMENT MANAGEMENT ===" << std::endl;
        std::cout << "1. Add Department" << std::endl;
        std::cout << "2. View All Departments" << std::endl;
        std::cout << "3. Assign Employee to Department" << std::endl;
        std::cout << "4. View Employees by Department" << std::endl;
        std::cout << "5. Back to Main Menu" << std::endl;
        std::cout << "=============================" << std::endl;
        
        int choice = getIntInput("Enter your choice: ");
        
        switch (choice) {
            case 1: {
                std::string deptName = getInput("Enter Department Name: ");
                addDepartment(deptName);
                break;
            }
            case 2: {
                viewAllDepartments();
                break;
            }
            case 3: {
                int empId = getIntInput("Enter Employee ID: ");
                std::string dept = getInput("Enter Department: ");
                assignEmployeeToDepartment(empId, dept);
                break;
            }
            case 4: {
                std::string dept = getInput("Enter Department: ");
                viewEmployeesByDepartment(dept);
                break;
            }
            case 5: {
                return;
            }
            default: {
                std::cout << "Invalid choice! Please try again." << std::endl;
            }
        }
    }
}

void EmployeeManager::attendanceManagementMenu() {
    while (true) {
        std::cout << "\n=== ATTENDANCE MANAGEMENT ===" << std::endl;
        std::cout << "1. Mark Daily Attendance" << std::endl;
        std::cout << "2. View Employee Attendance" << std::endl;
        std::cout << "3. View Monthly Attendance Report" << std::endl;
        std::cout << "4. Back to Main Menu" << std::endl;
        std::cout << "=============================" << std::endl;
        
        int choice = getIntInput("Enter your choice: ");
        
        switch (choice) {
            case 1: {
                int empId = getIntInput("Enter Employee ID: ");
                std::string date = getInput("Enter Date (YYYY-MM-DD): ");
                std::cout << "Enter Status (Present/Absent/Late): ";
                std::string status = getInput("");
                markAttendance(empId, date, status);
                break;
            }
            case 2: {
                int empId = getIntInput("Enter Employee ID: ");
                std::string month = getInput("Enter Month (YYYY-MM): ");
                viewEmployeeAttendance(empId, month);
                break;
            }
            case 3: {
                std::string month = getInput("Enter Month (YYYY-MM): ");
                viewMonthlyAttendanceReport(month);
                break;
            }
            case 4: {
                return;
            }
            default: {
                std::cout << "Invalid choice! Please try again." << std::endl;
            }
        }
    }
}

void EmployeeManager::reportsMenu() {
    while (true) {
        std::cout << "\n=== REPORTS ===" << std::endl;
        std::cout << "1. Department Report" << std::endl;
        std::cout << "2. Salary Report" << std::endl;
        std::cout << "3. Attendance Summary" << std::endl;
        std::cout << "4. Back to Main Menu" << std::endl;
        std::cout << "===============" << std::endl;
        
        int choice = getIntInput("Enter your choice: ");
        
        switch (choice) {
            case 1: {
                generateDepartmentReport();
                break;
            }
            case 2: {
                generateSalaryReport();
                break;
            }
            case 3: {
                generateAttendanceSummary();
                break;
            }
            case 4: {
                return;
            }
            default: {
                std::cout << "Invalid choice! Please try again." << std::endl;
            }
        }
    }
}

void EmployeeManager::run() {
    std::cout << "Welcome to Employee Management System!" << std::endl;
    
    while (true) {
        displayMenu();
        int choice = getIntInput("Enter your choice: ");
        
        switch (choice) {
            case 1: {
                employeeManagementMenu();
                break;
            }
            case 2: {
                departmentManagementMenu();
                break;
            }
            case 3: {
                attendanceManagementMenu();
                break;
            }
            case 4: {
                reportsMenu();
                break;  
            }
            case 5: {
                std::cout << "Thank you for using Employee Management System!" << std::endl;
                return;
            }
            default: {
                std::cout << "Invalid choice! Please try again." << std::endl;
            }
        }
    }
} 