#include <iostream>
#include <string>
using namespace std;
class HouseExpenses {//contained class
private:
    int waterBill;
    int Gasbill;
public:
    HouseExpenses(int w, int g) {
        waterBill = w;
        Gasbill = g;
    }
    void setWaterBill(int w1) {
        waterBill = w1;
    }
    void setGasBill(int g1) {
        Gasbill = g1;
    }
    int getWaterBill() {
        return waterBill;
    }
    int getGasbill() {
        return Gasbill;
    }
};

class Employee {//Base class
protected:
    string name;
    int id;

public:
    Employee(string n, int i) {
        name = n;
        id = i;
    }

    string getName() {
        return name;
    }

    int getId() {
        return id;
    }

    virtual double calculateSalary() = 0;//virtual function(abstract class)

    virtual ~Employee() {}   // important for safety
};

class HalfTime : public Employee {// derive class
private:
    int hoursWorked;
    float hourlyRate;

public:
    HalfTime(string n, int i, int hw, float hr)
        : Employee(n, i) {
        hoursWorked = hw;
        hourlyRate = hr;
    }

    double calculateSalary() {
        return hoursWorked * hourlyRate;
    }
};

class FullTime : public Employee {// derive+container class
private:
    float monthlySalary;
    float bonus;
    HouseExpenses h1;
public:
    FullTime(string n, int i, float ms, float b,int w, int g)
        : Employee(n, i), h1(w,g){
        monthlySalary = ms;
        bonus = b;
    }

    double calculateSalary() {
        
                return monthlySalary + bonus + h1.getWaterBill() +h1.getGasbill();
    }
};

int main() {
    int size;

    cout << "Enter number of employees: ";
    cin >> size;

    Employee** e = new Employee * [size];

    char c;
    string name;
    int id;

    float ms, b, hr;
    int hw,w, g;

    //  LOOP 1: INPUT + OBJECT CREATION
    for (int i = 0; i < size; i++) {

        cout << "\nEnter name: ";
        cin >> name;

        cout << "Enter id: ";
        cin >> id;

        cout << "Enter F for FullTime, H for HalfTime: ";
        cin >> c;

        if (c == 'F') {
            cout << "Enter monthly salary: ";
            cin >> ms;

            cout << "Enter bonus: ";
            cin >> b;
            cout << "enter water bill" << endl;
            cin >> w;
            cout << "enter gas bill" << endl;
            cin >> g;
            e[i] = new FullTime(name, id, ms, b,w,g);
        }
        else if (c == 'H') {
            cout << "Enter working hours: ";
            cin >> hw;

            cout << "Enter hourly rate: ";
            cin >> hr;
            
            e[i] = new HalfTime(name, id, hw, hr);
        }
    }

    //  LOOP 2: DISPLAY OUTPUT
    cout << "\n----- EMPLOYEE DATA -----\n";

    for (int i = 0; i < size; i++) {
        cout << "Name: " << e[i]->getName()
            << " | ID: " << e[i]->getId()
            << " | Salary: " << e[i]->calculateSalary() << endl;
           
           
    }

    //  LOOP 3: DELETE MEMORY
    for (int i = 0; i < size; i++) {
        delete e[i];
    }

    delete[] e;

    return 0;
}