#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Employee class
class Employee {
private:
    int id;
    string name;
    float salary;
public:
    Employee() {
        id = 0;
        name = "";
        salary = 0;
    }
    Employee(int id, string name, float salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
    }
    void input(int id) {
        this->id = id;
        cout << "Nhap ten nhan vien: ";
        getline(cin, name);
        cout << "Nhap luong nhan vien: ";
        cin >> salary;
        cin.ignore();
    }
    void printInfo() {
        cout << "ID: " << id << " - Ten: " << name << " - Luong: " << salary << endl;
    }
    int getId() {
        return id;
    }
    void setSalary(float salary) {
        this->salary = salary;
    }
};

// EmployeeManager class
class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;
public:
    EmployeeManager() {
        nextId = 3001;
    }

    void addEmployee() {
        Employee emp;
        emp.input(nextId);
        list.push_back(Employee(nextId, emp.getName(), emp.getSalary()));
        nextId++;
        cout << "Them nhan vien thanh cong!\n";
    }

    void showAll() {
        if (list.empty()) {
            cout << "Danh sach nhan vien rong!\n";
            return;
        }
        cout << "Danh sach nhan vien:\n";
        for (auto &emp : list) {
            emp.printInfo();
        }
    }

    void updateSalaryById() {
        int id;
        cout << "Nhap ma nhan vien can cap nhat luong: ";
        cin >> id;
        cin.ignore();
        bool found = false;
        for (auto &emp : list) {
            if (emp.getId() == id) {
                float newSalary;
                cout << "Nhap luong moi: ";
                cin >> newSalary;
                cin.ignore();
                emp.setSalary(newSalary);
                cout << "Cap nhat luong thanh cong!\n";
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Khong tim thay nhan vien co ma " << id << "!\n";
        }
    }

    void deleteById() {
        int id;
        cout << "Nhap ma nhan vien can xoa: ";
        cin >> id;
        cin.ignore();
        bool found = false;
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->getId() == id) {
                list.erase(it);
                cout << "Xoa nhan vien thanh cong!\n";
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Khong tim thay nhan vien co ma " << id << "!\n";
        }
    }

    void menu() {
        while (true) {
            cout << "----- MENU -----\n";
            cout << "1. Them nhan vien\n";
            cout << "2. Hien thi danh sach\n";
            cout << "3. Cap nhat luong\n";
            cout << "4. Xoa nhan vien\n";
            cout << "5. Thoat\n";
            cout << "----------------\n";
            cout << "Chon chuc nang [1-5]: ";
            string choice;
            getline(cin, choice);
            if (choice == "1") {
                addEmployee();
            }
            else if (choice == "2") {
                showAll();
            }
            else if (choice == "3") {
                updateSalaryById();
            }
            else if (choice == "4") {
                deleteById();
            }
            else if (choice == "5") {
                cout << "Tam biet!\n";
                break;
            }
            else {
                cout << "Lua chon khong hop le. Vui long chon lai!\n";
            }
            cout << endl;
        }
    }
    // Các hàm getName và getSalary để lấy tên/lương (do input tạm dùng đối tượng rỗng ở addEmployee)
    // Nếu muốn input trực tiếp vào list.push_back thì nên sửa cách lấy tên và lương trong input hoặc tạo setter/getter cho name và salary
    // Để đơn giản tạo thêm các hàm tạm:
    string getNameOfEmp(const Employee &emp) const { return emp.name; }
    float getSalaryOfEmp(const Employee &emp) const { return emp.salary; }
};

// Để hỗ trợ EmployeeManager::addEmployee (vì cần get name, salary từ emp dummy input)
string Employee::getName() { return name; }
float Employee::getSalary() { return salary; }

// main function
int main() {
    EmployeeManager em;
    em.menu();
    return 0;
}

