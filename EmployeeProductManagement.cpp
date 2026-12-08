#include <iostream>
#include <string>
#include <tuple>
#include <memory>
#include <limits>
#include <typeinfo>

class Employee {
private:
	int id;
	std::string name;
	int age;
	std::string department;

public:
	Employee(int i, std::string n, int a, std::string d);
	~Employee();
	void setAge();
	void getEmployee();
};

Employee::Employee(int i, std::string n, int a, std::string d) {
	this->id = i;
	this->name = n;
	this->age = a;
	this->department = d;
}
Employee::~Employee() {
	std::cout << "Employee " << name << " with address " << this << " is destroying!" << std::endl;
}

void Employee::setAge() {
	int a;
	while (true) {
		std::cout << "Enter age of " << this->name << ":";
		std::cin >> a;
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Something is wrong.Try Again:";
			continue;
		}
		if (a<18) {
			std::cout << "Emplpyee should to be 18:";
			continue;
		}
		break;
	}
	std::cout << "Age Change is succesfully from " << this->age << " to " << a <<" !!!!"<< std::endl;
	this->age = a;
}

void Employee::getEmployee() {
	std::cout << "---Information of Employee---\n"
		<< "ID:" << this->id 
		<< "\nName:" << this->name
		<< "\nAge:" << this->age 
		<< "\nDepartment:" << this->department << "\n";
}

union EmployeeData {
	int EmpN;
	double EmpS;
};

double prices[] = { 1.23,12.78,10.00 };
std::string products[] = { "Glass","Book","Pizza" };

std::tuple<int, double, std::string>get_pr_data(int i) {
	int q;
	while (true) {
		std::cout << "Enter Quantity:";
		std::cin >> q;
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input.Try Again:";
			continue;
		}
		if (q <= 0) {
			std::cout << "Quantity can't be 0 or negative!!!.Try Again:";
			continue;
		}
		break;
	}
	return std::make_tuple(q, q * prices[i], products[i]);
}

int main() {
	Employee e1(1, "Okan Ahmedov", 21, "IT");
	Employee* pe2=new Employee(2, "Deniz Kobak", 23, "Tourism");
	delete pe2;

	auto e3 = std::make_shared<Employee>(
		3, "Hakan Mustafov", 21, "IT"
	);

	std::shared_ptr<Employee> e4 = e3;

	std::cout << "Use Count:" << e4.use_count() << std::endl;
    std::cout << "Use Count:" << e3.use_count() << std::endl;
	EmployeeData e11;
	e11.EmpN = 1;
	std::cout <<"Employee Number:" << e11.EmpN << std::endl;
	e11.EmpS = 1700.99;
	std::cout <<"Salary:"<<e11.EmpS << std::endl;

	e1.getEmployee();
	e1.setAge();
	e1.getEmployee();
	

	EmployeeData e12;
	e12.EmpN = 2;
	std::cout << "Employee Number:" << e12.EmpN << std::endl;
	e12.EmpS = 1300.99;
	std::cout << "Salary:" << e12.EmpS << std::endl;
	int i;
	while (true) {
		std::cout << "Enter index for data of products:";
		std::cin >> i;
		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid index!Try Again:";
			continue;
		}
		if (i<0 || i >= size(products)) {
			std::cout << "Invalid index!Try Again:";
			continue;
		}
		break;
	}

    auto res = get_pr_data(i);
	std::cout <<"Quantity:" << std::get<0>(res) << std::endl;
	std::cout <<"Total:" << std::get<1>(res) << std::endl;
	std::cout <<"Product:" << std::get<2>(res) << std::endl;

	auto [qu, t, p] = res;
	std::cout <<"Quantity:" << qu << std::endl;
	std::cout <<"Total:" << t << std::endl;
	std::cout <<"Product:" << p << std::endl;
}