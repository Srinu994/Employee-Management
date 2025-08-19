// Employee Management System (EMS)
// --------------------------------
// This program manages employees and departments, tracks attendance, and calculates salaries.
// All data is stored in memory and lost when the program exits.

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <limits>
#include <cctype>

using namespace std;

// ---------- Domain Types ----------
// Attendance status for each day
enum class Att : char { Present='P', Absent='A', Leave='L' };

// Department information
struct Department {
    int id{};           // Unique department ID
    string name;        // Department name
};

// Employee information
struct Employee {
    int id{};           // Unique employee ID
    string name;        // Employee name
    int deptId{};       // Department ID
    string position;    // Job position
    double baseSalary{};     // Monthly base salary
    double allowances{};     // Monthly allowances
    double deductions{};     // Monthly deductions
    string joiningDate;      // Joining date (YYYY-MM-DD)
    unordered_map<string, vector<Att>> attendance; // Attendance records (YYYY-MM -> daily statuses)
};

// ---------- Utilities ----------
// Trim whitespace from both ends of a string
static string trim(const string &s){
    size_t b = s.find_first_not_of(" \t\r\n");
    if(b==string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e-b+1);
}

// Convert string to uppercase
static string upper(string s){ for(char &c: s) c = (char)toupper((unsigned char)c); return s; }

// Check if string is in YYYY-MM format
static bool isYearMonth(const string &ym){
    if(ym.size()!=7 || ym[4]!='-') return false;
    for(int i=0;i<4;i++) if(!isdigit((unsigned char)ym[i])) return false;
    if(!isdigit((unsigned char)ym[5]) || !isdigit((unsigned char)ym[6])) return false;
    return true;
}

// ---------- Core System ----------
// Main EMS class
class EMS {
    vector<Employee> employees;   // All employees
    vector<Department> depts;     // All departments

    // Find employee by ID
    Employee* findEmp(int id){
        for (auto &e: employees) if(e.id==id) return &e;
        return nullptr;
    }
    // Find department by ID
    Department* findDept(int id){
        for (auto &d: depts) if(d.id==id) return &d;
        return nullptr;
    }

public:
    // Department Management
    void addDept(){
        Department d; cout << "Dept ID: "; cin >> d.id; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        if(findDept(d.id)){ cout << "Dept ID already exists.\n"; return; }
        cout << "Dept Name: "; getline(cin, d.name); d.name = trim(d.name);
        if(d.name.empty()){ cout << "Name cannot be empty.\n"; return; }
        depts.push_back(d); cout << "Department added.\n";
    }
    void listDepts(){
        if(depts.empty()){ cout << "No departments.\n"; return; }
        cout << left << setw(8) << "ID" << "Name\n";
        for (auto &d: depts) cout << left << setw(8) << d.id << d.name << "\n";
    }
    void editDept(){
        int id; cout << "Dept ID to edit: "; cin >> id; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        auto *d = findDept(id); if(!d){ cout << "Not found.\n"; return; }
        cout << "New name: "; string nm; getline(cin, nm); nm = trim(nm);
        if(nm.empty()){ cout << "Name cannot be empty.\n"; return; }
        d->name = nm; cout << "Updated.\n";
    }
    void deleteDept(){
        int id; cout << "Dept ID to delete: "; cin >> id; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        for (auto &e: employees) if(e.deptId==id){ cout << "Cannot delete: employees assigned.\n"; return; }
        auto it = remove_if(depts.begin(), depts.end(), [&](const Department &d){return d.id==id;});
        if(it==depts.end()){ cout << "Not found.\n"; return; }
        depts.erase(it, depts.end()); cout << "Deleted.\n";
    }

    // Employee CRUD
    void addEmp(){
        Employee e; cout << "Emp ID: "; cin >> e.id; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        if(findEmp(e.id)){ cout << "Emp ID exists.\n"; return; }
        cout << "Name: "; getline(cin, e.name); e.name = trim(e.name);
        cout << "Dept ID: "; cin >> e.deptId; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        if(!findDept(e.deptId)){ cout << "Dept not found.\n"; return; }
        cout << "Position: "; getline(cin, e.position);
        cout << "Base Salary (monthly): "; cin >> e.baseSalary; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "Allowances: "; cin >> e.allowances; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "Deductions: "; cin >> e.deductions; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "Joining Date (YYYY-MM-DD): "; getline(cin, e.joiningDate);
        employees.push_back(e); cout << "Employee added.\n";
    }
    void viewEmp(){
        int id; cout << "Emp ID: "; cin >> id; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        auto *e = findEmp(id); if(!e){ cout << "Not found.\n"; return; }
        cout << "ID: " << e->id << "\nName: " << e->name << "\nDept ID: " << e->deptId
             << "\nPosition: " << e->position << "\nBase: " << fixed << setprecision(2) << e->baseSalary
             << " Allow: " << e->allowances << " Deduct: " << e->deductions
             << "\nJoined: " << e->joiningDate << "\n";
    }
    void updateEmp(){
        int id; cout << "Emp ID to update: "; cin >> id; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        auto *e = findEmp(id); if(!e){ cout << "Not found.\n"; return; }
        cout << "1) Name 2) Dept 3) Position 4) Base 5) Allowances 6) Deductions\nChoice: ";
        int c; cin>>c; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        switch(c){
            case 1: { cout << "New name: "; string s; getline(cin,s); e->name=trim(s); break; }
            case 2: { cout << "New Dept ID: "; int d; cin>>d; cin.ignore(numeric_limits<streamsize>::max(),'\n'); if(findDept(d)) e->deptId=d; else cout<<"Dept not found.\n"; break; }
            case 3: { cout << "New position: "; string s; getline(cin,s); e->position=s; break; }
            case 4: { cout << "New base: "; double v; cin>>v; e->baseSalary=v; break; }
            case 5: { cout << "New allowances: "; double v; cin>>v; e->allowances=v; break; }
            case 6: { cout << "New deductions: "; double v; cin>>v; e->deductions=v; break; }
            default: cout << "Invalid.\n"; return;
        }
        cout << "Updated.\n";
    }
    void deleteEmp(){
        int id; cout << "Emp ID to delete: "; cin >> id; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        auto it = remove_if(employees.begin(), employees.end(), [&](const Employee &x){return x.id==id;});
        if(it==employees.end()){ cout << "Not found.\n"; return; }
        employees.erase(it, employees.end()); cout << "Deleted.\n";
    }

    // List, Sorting, Filtering
    void listEmps(){
        if(employees.empty()){ cout << "No employees.\n"; return; }
        cout << left << setw(6) << "ID" << setw(18) << "Name" << setw(8) << "Dept" << setw(14) << "Position"
             << setw(10) << "Base" << setw(10) << "Allow" << setw(10) << "Deduct" << setw(12) << "Joined" << "\n";
        for (auto &e: employees){
            cout << left << setw(6) << e.id
                 << setw(18) << (e.name.size()>16? e.name.substr(0,16):e.name)
                 << setw(8) << e.deptId
                 << setw(14) << (e.position.size()>12? e.position.substr(0,12):e.position)
                 << setw(10) << fixed << setprecision(2) << e.baseSalary
                 << setw(10) << e.allowances
                 << setw(10) << e.deductions
                 << setw(12) << e.joiningDate << "\n";
        }
    }
    void sortEmps(){
        cout << "Sort by: 1) Name 2) Salary 3) JoiningDate\nChoice: ";
        int c; cin>>c; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        switch(c){
            case 1: sort(employees.begin(), employees.end(), [](const auto&a,const auto&b){return upper(a.name)<upper(b.name);} ); break;
            case 2: sort(employees.begin(), employees.end(), [](const auto&a,const auto&b){
                        double sa = a.baseSalary+a.allowances-a.deductions;
                        double sb = b.baseSalary+b.allowances-b.deductions;
                        if(sa == sb) return a.id < b.id;
                        return sa < sb;
                    }); break;
            case 3: sort(employees.begin(), employees.end(), [](const auto&a,const auto&b){return a.joiningDate < b.joiningDate;}); break;
            default: cout << "Invalid.\n"; return;
        }
        cout << "Sorted.\n";
    }
    void filterEmps(){
        cout << "Filter: 1) Dept 2) SalaryRange\nChoice: ";
        int c; cin>>c; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        if(c==1){
            int d; cout << "Dept ID: "; cin>>d; cin.ignore(numeric_limits<streamsize>::max(),'\n');
            for (auto &e: employees) if(e.deptId==d) cout << e.id << " " << e.name << "\n";
        } else if(c==2){
            double lo, hi; cout << "Min Max: "; cin>>lo>>hi; cin.ignore(numeric_limits<streamsize>::max(),'\n');
            for (auto &e: employees){
                double sal = e.baseSalary+e.allowances-e.deductions;
                if(sal>=lo && sal<=hi) cout<<e.id<<" "<<e.name<<" "<<fixed<<setprecision(2)<<sal<<"\n";
            }
        } else { cout << "Invalid.\n"; }
    }

    // Search by multiple criteria
    void searchEmps(){
        string nameSub; int dept=-1; double minS=-1, maxS=-1; string joinedAfter, joinedBefore;
        cout << "Name contains (leave empty for any): "; getline(cin, nameSub);
        cout << "Dept ID (-1 for any): "; cin>>dept; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "Min salary (-1 any): "; cin>>minS; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "Max salary (-1 any): "; cin>>maxS; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        cout << "Joined after YYYY-MM-DD (empty any): "; getline(cin, joinedAfter);
        cout << "Joined before YYYY-MM-DD (empty any): "; getline(cin, joinedBefore);

        string nameSubU = upper(nameSub);
        for (auto &e: employees){
            double sal = e.baseSalary+e.allowances-e.deductions;
            bool ok = true;
            if(!nameSub.empty() && upper(e.name).find(nameSubU)==string::npos) ok=false;
            if(dept!=-1 && e.deptId!=dept) ok=false;
            if(minS!=-1 && sal<minS) ok=false;
            if(maxS!=-1 && sal>maxS) ok=false;
            if(!joinedAfter.empty() && e.joiningDate < joinedAfter) ok=false;
            if(!joinedBefore.empty() && e.joiningDate > joinedBefore) ok=false;
            if(ok) cout << e.id << " " << e.name << " " << fixed << setprecision(2) << sal << " " << e.joiningDate << "\n";
        }
    }

    // Attendance & Salary
    void markAttendance(){
        int id; cout << "Emp ID: "; cin>>id; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        auto *e = findEmp(id); if(!e){ cout<<"Not found.\n"; return; }
        string ym; cout << "Year-Month (YYYY-MM): "; getline(cin, ym);
        if(!isYearMonth(ym)){ cout << "Invalid YYYY-MM.\n"; return; }
        int day; cout << "Day number (1..N): "; cin>>day; cin.ignore(numeric_limits<streamsize>::max(),'\n');
        char s; cout << "Status P/A/L: "; cin>>s; cin.ignore(numeric_limits<streamsize>::max(),'\n'); s=(char)toupper((unsigned char)s);
        if(s!='P'&&s!='A'&&s!='L'){ cout<<"Invalid status.\n"; return; }
        auto &vec = e->attendance[ym];
        if((int)vec.size()<day) vec.resize(day, Att::Leave); // default to Leave, not Absent
        vec[day-1] = (s=='P'?Att::Present: s=='A'?Att::Absent:Att::Leave);
        cout << "Attendance saved.\n";
    }
    void monthReport(){
        string ym; cout << "Year-Month (YYYY-MM): "; getline(cin, ym);
        if(!isYearMonth(ym)){ cout << "Invalid YYYY-MM.\n"; return; }
        cout << left << setw(6) << "ID" << setw(18) << "Name" << setw(10) << "Present" << setw(10) << "Working" << setw(12) << "Salary" << "\n";
        for (auto &e: employees){
            auto it = e.attendance.find(ym);
            int working = 0, present = 0;
            if(it!=e.attendance.end()){
                for(auto a: it->second){
                    if(a==Att::Present || a==Att::Absent || a==Att::Leave) working++;
                    if(a==Att::Present) present++;
                }
            }
            double base = e.baseSalary + e.allowances - e.deductions;
            double salary = (working>0) ? base * ((double)present / working) : 0.0;
            cout << left << setw(6) << e.id
                 << setw(18) << (e.name.size()>16? e.name.substr(0,16):e.name)
                 << setw(10) << present
                 << setw(10) << working
                 << setw(12) << fixed << setprecision(2) << salary << "\n";
        }
    }

    // Display main menu and handle user input
    void menu(){
        while(true){
            cout << "\n========================================\n";
            cout << "      Employee Management System (EMS)\n";
            cout << "========================================\n";
            cout << "[1] Add Employee\n";
            cout << "[2] View Employee\n";
            cout << "[3] Update Employee\n";
            cout << "[4] Delete Employee\n";
            cout << "[5] List All Employees\n";
            cout << "[6] Sort Employees\n";
            cout << "[7] Filter Employees\n";
            cout << "[8] Search Employees\n";
            cout << "[9] Add Department\n";
            cout << "[10] List Departments\n";
            cout << "[11] Edit Department\n";
            cout << "[12] Delete Department\n";
            cout << "[13] Mark Attendance\n";
            cout << "[14] Monthly Attendance Report\n";
            cout << "[0] Exit\n";
            cout << "----------------------------------------\n";
            cout << "Enter your choice (0-14): ";
            int ch;
            if(!(cin>>ch)){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                cout << "Invalid input. Please enter a number between 0 and 14.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            switch(ch){
                case 1: addEmp(); break;
                case 2: viewEmp(); break;
                case 3: updateEmp(); break;
                case 4: deleteEmp(); break;
                case 5: listEmps(); break;
                case 6: sortEmps(); break;
                case 7: filterEmps(); break;
                case 8: searchEmps(); break;
                case 9: addDept(); break;
                case 10: listDepts(); break;
                case 11: editDept(); break;
                case 12: deleteDept(); break;
                case 13: markAttendance(); break;
                case 14: monthReport(); break;
                case 0: cout << "Thank you for using EMS. Goodbye!\n"; return;
                default: cout << "Invalid choice. Please select a valid option.\n"; break;
            }
        }
    }
};

// Entry point
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    EMS app;
    app.menu();
    // All data is lost when program exits
}
