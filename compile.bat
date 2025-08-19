@echo off
echo Compiling Employee Management System...
g++ -std=c++11 -Wall -Wextra main.cpp Employee.cpp Attendance.cpp EmployeeManager.cpp -o ems.exe
if %errorlevel% equ 0 (
    echo Compilation successful!
    echo Running the application...
    ems.exe
) else (
    echo Compilation failed!
    pause
) 