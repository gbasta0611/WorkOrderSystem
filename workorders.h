#pragma once
#ifndef BASTA_WORKORDERS_H
#define BASTA_WORKORDERS_H

#include <map>
#include <vector>
#include <string>
#include <iostream>
#include <set>
#include <cstdlib>

//template for getting user inpur
template <typename T>
	T getInput(const std::string& prompt) {
    	T value;
    	std::cout << prompt;
    	while (!(std::cin >> value)) {
        	if (std::cin.eof()) {
            		std::exit(0);
        	}
        	std::cin.clear();
        	std::cin.ignore(1000, '\n');
        	std::cout << "Invalid input. " << prompt;
    	}
    	std::cin.ignore(1000, '\n');
    	return value;
}

//product class
class Product {
private:
	int productID;
	std::string productName;
	std::string productCategory;
	int productTime;
	double cost;
public:
	Product(int productID = 0, std::string productName = "", std::string productCategory = "", int productTime = 0, double cost = 0.0);
	//get
	int get_productID() const;
	std::string get_productName() const;
	std::string get_productCategory() const;
	int get_productTime() const;
	double get_cost() const;

	//set
	void set_productID(int);
	void set_productName(const std::string&);
	void set_productCategory(const std::string&);
	void set_productTime(int);
	void set_cost(double);

	//member funcs
	double calculateTotalCost(int quantity) const;
    	int calculateTotalProductionTime(int quantity) const;
};

class WorkOrder {
private:
	int orderID;
	int productID;
	int orderQuantity;
	int completedQuantity;
	std::string priority;
	std::string orderStatus;
	int stationID;
	std::string dueDate;
public:
	WorkOrder(int orderID = 0, int productID = 0, int orderQuantity = 0, int completedQuantity = 0, std::string priority = "", std::string orderStatus = "", int stationID = 0, std::string dueDate = "YYYY-MM-DD");

	//get
	int get_orderID() const;
	int get_productID() const;
	int get_orderQuantity() const;
	int get_completedQuantity() const;
	std::string get_priority() const;
	std::string get_orderStatus() const;
	int get_stationID() const;
	std::string get_dueDate() const;

	//set
	void set_orderID(int);
	void set_productID(int);
	void set_orderQuantity(int);
	void set_completedQuantity(int);
	void set_priority(std::string);
	void set_orderStatus(std::string);
	void set_stationID(int);
	void set_dueDate(std::string);

	//functons
    	int getRemainingQuantity() const;
    	bool isActive() const;
};

class Workstation {
private:
	int stationID;
	std::string stationName;
	std::string department;
	std::string status;
public:
	Workstation(int stationID = 0, std::string stationName = "", std::string department = "", std::string status = "Inactive");

	//get
	int get_stationID() const;
	std::string get_stationName() const;
	std::string get_department() const;
	std::string get_status() const;

	//set
	void set_stationID(int);
	void set_stationName(std::string);
	void set_department(std::string);
	void set_status(std::string);

	//helper function
	bool isActive() const;
};

//4th class for everything else
class WorkOrderSystem {
private:
	std::map<int, Product> products;
    	std::map<int, Workstation> workstations;
    	std::vector<WorkOrder> workOrders;
    	std::set<int> activeStations;
public:
	//read data
    	void loadData();
    	void loadProducts();
    	void loadWorkstations();
    	void loadWorkOrders();

	//write data
    	void saveData();
    	void saveProducts();
    	void saveWorkstations();
    	void saveWorkOrders();

	//display functions
    	void displayWorkOrders() const;
    	void displayProducts() const;
    	void displayWorkstations() const;

	//managing orders
    	void createWorkOrder();
    	void assignWorkOrder();
    	void updateProductionProgress();
    	void updateWorkOrderStatus();

	//search/sort functions
    	void searchWorkOrders() const;
    	void sortWorkOrders();
    	void filterWorkOrders() const;

	//reports
    	void generateReports() const;

};

#endif









