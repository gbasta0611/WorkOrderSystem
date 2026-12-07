#include "workorders.h"
#include <string>
#include <stdexcept>
#include <vector>
#include <map>
#include <set>

using namespace std;

//product setters and getters wrote these and had claude do the workorders and worksattion ones using it as an example to save time
Product::Product(int productID, string productName, string productCategory, int productTime, double cost){
	set_productID(productID);
	set_productName(productName);
	set_productCategory(productCategory);
	set_productTime(productTime);
	set_cost(cost);
}

void Product::set_productID(int productID_p) {
    	if (productID_p < 0) {
        	throw std::invalid_argument("Product ID must be positive.");
    	}
    	productID = productID_p;
}

int Product::get_productID() const{
	return productID;
}

void Product::set_productName(const string& productName_p) {
    	if (productName_p.size() > 120) {
        	throw invalid_argument("Name must be 1 to 120 characters.");
    	}
    	productName = productName_p;
}

string Product::get_productName() const{
	return productName;
}

void Product::set_productCategory(const string& productCategory_p) {
    	if (productCategory_p.size() > 120) {
        	throw invalid_argument("Category Error.");
    	}
    	productCategory = productCategory_p;
}

string Product::get_productCategory() const{
	return productCategory;
}

void Product::set_productTime(int productTime_p) {
    	if (productTime_p < 0) {
        	throw invalid_argument("Production time cannot be negative.");
    	}
    	productTime = productTime_p;
}

int Product::get_productTime() const{
	return productTime;
}

void Product::set_cost(double cost_p) {
    	if (cost_p < 0.0) {
        	throw invalid_argument("Cost cannot be negative.");
    	}
    	cost = cost_p;
}

double Product::get_cost() const{
	return cost;
}

//helper functions
double Product::calculateTotalCost(int quantity) const{
	return cost * quantity;
}

int Product::calculateTotalProductionTime(int quantity) const {
    	return productTime * quantity;
}

//work orders

WorkOrder::WorkOrder(int orderID, int productID, int orderQuantity, int completedQuantity, string priority, string orderStatus, int stationID, string dueDate){
	set_orderID(orderID);
	set_productID(productID);
	set_orderQuantity(orderQuantity);
	set_completedQuantity(completedQuantity);
	set_priority(priority);
	set_orderStatus(orderStatus);
	set_stationID(stationID);
	set_dueDate(dueDate);
}

void WorkOrder::set_orderID(int orderID_p) {
    	if (orderID_p < 0) {
        	throw invalid_argument("Order ID must be positive.");
    	}
    	orderID = orderID_p;
}
int WorkOrder::get_orderID() const {
    	return orderID;
}

void WorkOrder::set_productID(int productID_p) {
    	if (productID_p < 0) {
        	throw invalid_argument("Product ID must be positive.");
    	}
    	productID = productID_p;
}
int WorkOrder::get_productID() const {
    	return productID;
}

void WorkOrder::set_orderQuantity(int orderQuantity_p) {
    	if (orderQuantity_p < 0) {
        	throw invalid_argument("Order quantity must be positive.");
    	}
    	orderQuantity = orderQuantity_p;
}
int WorkOrder::get_orderQuantity() const {
    	return orderQuantity;
}

void WorkOrder::set_completedQuantity(int completedQuantity_p) {
    	if (completedQuantity_p < 0 || completedQuantity_p > orderQuantity) {
        	throw invalid_argument("Completed quantity must be between 0 and the order quantity.");
    	}
    	completedQuantity = completedQuantity_p;
}
int WorkOrder::get_completedQuantity() const {
    	return completedQuantity;
}

void WorkOrder::set_priority(string priority_p) {
    	if (priority_p.size() > 50) {
        	throw invalid_argument("Priority Error.");
    	}
    	priority = priority_p;
}
string WorkOrder::get_priority() const {
    	return priority;
}

void WorkOrder::set_orderStatus(string orderStatus_p) {
    	if (orderStatus_p.size() > 50) {
        	throw invalid_argument("Order status cannot be that long.");
    	}
    	orderStatus = orderStatus_p;
}
string WorkOrder::get_orderStatus() const {
    	return orderStatus;
}

void WorkOrder::set_stationID(int stationID_p) {
    	if (stationID_p < 0) {
        	throw invalid_argument("Station ID cannot be negative.");
    	}
    	stationID = stationID_p;
}
int WorkOrder::get_stationID() const {
    	return stationID;
}

void WorkOrder::set_dueDate(string dueDate_p) {
    	if (dueDate_p.size() > 500) {
        	throw invalid_argument("Due date error.");
    	}
    	dueDate = dueDate_p;
}
string WorkOrder::get_dueDate() const {
    	return dueDate;
}

//helpers
int WorkOrder::getRemainingQuantity() const {
    	return orderQuantity - completedQuantity;
}

bool WorkOrder::isActive() const {
    	return orderStatus == "Pending" ||
          	orderStatus == "In Progress" ||
           	orderStatus == "On Hold";
}


//workstations

Workstation::Workstation(int stationID, string stationName, string department, string status){
	set_stationID(stationID);
	set_stationName(stationName);
	set_department(department);
	set_status(status);
}

void Workstation::set_stationID(int stationID_p) {
    if (stationID_p < 0) {
        throw invalid_argument("Station ID must be positive.");
    }
    stationID = stationID_p;
}
int Workstation::get_stationID() const {
    return stationID;
}

void Workstation::set_stationName(string stationName_p) {
    if (stationName_p.size() > 20) {
        throw invalid_argument("Station name is too long.");
    }
    stationName = stationName_p;
}
string Workstation::get_stationName() const {
    return stationName;
}

void Workstation::set_department(string department_p) {
    if (department_p.size() > 30) {
        throw invalid_argument("Department cannot be that");
    }
    department = department_p;
}
string Workstation::get_department() const {
    return department;
}

void Workstation::set_status(string status_p) {
    if (status_p.size() > 15) {
        throw invalid_argument("status cant be that long");
    }
    status = status_p;
}
string Workstation::get_status() const {
    return status;
}


//helper
bool Workstation::isActive() const {
    	return status == "Active";
}


//workordersystem class stuff


