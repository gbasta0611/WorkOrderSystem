#include "workorders.h"
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <fstream>
#include <sstream>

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
    	if (stationName_p.size() > 50) {
        	throw invalid_argument("Station name is too long.");
    	}
    	stationName = stationName_p;
}
string Workstation::get_stationName() const {
    	return stationName;
}

void Workstation::set_department(string department_p) {
    	if (department_p.size() > 50) {
        	throw invalid_argument("Department cannot be that");
    	}
    	department = department_p;
}
string Workstation::get_department() const {
    	return department;
}

void Workstation::set_status(string status_p) {
    	if (status_p.size() > 50) {
        	throw invalid_argument("status cant be that long");
    	}
	    status = status_p;
}
string Workstation::get_status() const {
    	return status;
}


//helper
bool Workstation::isActive() const {
    	return status == "Operational";
}


//workordersystem class stuff

const string products_file = "products.txt";
const string stations_file = "stations.txt";
const string orders_file = "orders.txt";

void WorkOrderSystem::loadProducts(){
	ifstream input_file(products_file);
	if (input_file) {
		string line;
		getline(input_file, line); // to skip the header line
		while(getline(input_file, line)){
			stringstream ss(line);

			int id;
			int time;
			double cost;
			string name;
			string category;

			ss >> id >> ws; //skip whitespace
			getline(ss, name, '\t');
            		getline(ss, category, '\t');
            		ss >> time >> cost;
			// make sure it opens and id is unique
            		if (ss && !products.count(id)) {
    				products[id] = Product(id, name, category, time, cost);
			}
	       }
	} else {
        	cout << "Could not open " << products_file << '\n';
    	}
}

void WorkOrderSystem::loadWorkstations(){
	ifstream input_file(stations_file);
	if (input_file) {
		string line;
		getline(input_file, line);
		while(getline(input_file, line)){
			stringstream ss(line);

			int id;
			string name;
			string department;
			string status;

			ss >> id >> ws;
            		getline(ss, name, '\t');
            		getline(ss, department, '\t');
            		getline(ss, status, '\t');

            		if (ss && !workstations.count(id)) {
    				workstations[id] = Workstation(id, name, department, status);
    				if (workstations[id].isActive()) {//isActive helper
        				activeStations.insert(id);
    				}
			}
		}
	} else {
                cout << "Could not open " << stations_file << '\n';
        }
}

void WorkOrderSystem::loadWorkOrders(){
	ifstream input_file(orders_file);
	if(input_file) {
		string line;
		getline(input_file, line);
		while(getline(input_file, line)){
			stringstream ss(line);

			int id;
			int productID;
			int quantity;
			int completed;
			int stationID;
			string priority;
			string status;
			string dueDate;

			ss >> id >> productID >> quantity >> completed >> ws;
			getline(ss, priority, '\t');
            		getline(ss, status, '\t');
            		ss >> stationID >> dueDate;

            		bool duplicate = false; //for unique id
            		for (const WorkOrder& order : workOrders) {
                		if (order.get_orderID() == id) {
                    			duplicate = true; // if its a duplicate then skip it
                		}
            		}
				//if its not a duplicate, the file reads, the product exists, the workstation exists then add to vector
            		if (ss && !duplicate && products.count(productID) && (stationID == 0 || workstations.count(stationID))) {
                		workOrders.push_back(WorkOrder(id, productID, quantity, completed, priority, status, stationID, dueDate));
            		}
		}
	} else {
                cout << "Could not open " << orders_file << '\n';
        }
}

void WorkOrderSystem::loadData() {
	loadProducts();
	loadWorkstations();
	loadWorkOrders();
}


//display functions
//had claude do the first one and last one so it actually looks nice

void WorkOrderSystem::displayProducts() const {
    cout << "\n" <<left
         << setw(5)  << "ID"
         << setw(26) << "Product"
         << setw(23) << "Category"
         << setw(10) << "Minutes"
         << "Cost" << '\n';
    cout << string(72, '-') << '\n';

    for (const auto& pair : products) {
        const Product& p = pair.second;
        cout << left
             << setw(5)  << p.get_productID()
             << setw(26) << p.get_productName()
             << setw(23) << p.get_productCategory()
             << setw(10) << p.get_productTime()
             << '$' << fixed << setprecision(2) << p.get_cost() << '\n';
    }
}

void WorkOrderSystem::displayWorkstations() const {
    cout << "\n" <<left
         << setw(5)  << "ID"
         << setw(27) << "Workstation"
         << setw(19) << "Department"
         << "Status" << '\n';
    cout << string(68, '-') << '\n';

    for (const auto& pair : workstations) {
        const Workstation& s = pair.second;
        cout << left
             << setw(5)  << s.get_stationID()
             << setw(27) << s.get_stationName()
             << setw(19) << s.get_department()
             << s.get_status() << '\n';
    }
}

void WorkOrderSystem::displayWorkOrders() const {
    cout << "\n" << left
         << setw(6)  << "ID"
         << setw(26) << "Product"
         << setw(11) << "Done"
         << setw(10) << "Priority"
         << setw(13) << "Status"
         << setw(12) << "Station"
         << "Due Date" << '\n';
    cout << string(88, '-') << '\n';

    for (const WorkOrder& order : workOrders) {
        string progress = to_string(order.get_completedQuantity()) + "/"
                        + to_string(order.get_orderQuantity());

        string station = "Unassigned";
        if (order.get_stationID() != 0) {
            station = to_string(order.get_stationID());
        }

        cout << left
             << setw(6)  << order.get_orderID()
             << setw(26) << products.at(order.get_productID()).get_productName()
             << setw(11) << progress
             << setw(10) << order.get_priority()
             << setw(13) << order.get_orderStatus()
             << setw(12) << station
             << order.get_dueDate() << '\n';
    }
}

void WorkOrderSystem::createWorkOrder(){
	displayProducts();

	int productID;
	while(true){
    		productID = getInput<int>("\nProduct ID: ");
    		if (!products.count(productID)) {
        		cout << "That product does not exist.\n";
    		}
    		else {
			break;
    		}
	}

	int quantity;
	while(true){
    		quantity = getInput<int>("Quantity: ");
    		if (quantity <= 0) {
        		cout << "Quantity must be greater than zero.\n";
    		}
    		else{
			break;
    		}
    	}

	string priority;
	while(true){
    		priority = getInput<string>("Priority (High, Medium, Low): ");
    		if (priority != "High" && priority != "Medium" && priority != "Low") {
        		cout << "Invalid priority.\n";
    		} else {
			break;
    		}
    	}

    	string dueDate;
    	while(true){
		//used chatpgt to do the date format handling
    		dueDate = getInput<string>("Due date (YYYY-MM-DD): ");
    		if (dueDate.size() != 10 || dueDate[4] != '-' || dueDate[7] != '-') {
        		cout << "Invalid date format.\n";
    		} else {
			break;
    		}
    	}

    	//'increment' the ids so its uniqeu
    	int orderID = 1001;
    	for (const WorkOrder& order : workOrders) {
        	if (order.get_orderID() >= orderID) {
            		orderID = order.get_orderID() + 1;
        	}
    	}

    	workOrders.push_back(WorkOrder(orderID, productID, quantity, 0,
                                   priority, "Pending", 0, dueDate));
    	cout << "Created work order " << orderID << ".\n";
}

void WorkOrderSystem::assignWorkOrder(){
	if(workOrders.empty()) {
		cout << "No unassigned work orders.\n";
		return;
	}

	displayWorkOrders();

	//get work order to assign
	WorkOrder* order = nullptr;
	while (order == nullptr) {
		int orderID = getInput<int>("\n\nWhat work order to assign: ");
		if (orderID == 0) {
			//cancel if 0
			return;
		}

		for(WorkOrder& w : workOrders){
			if (w.get_orderID() == orderID){
				order = &w;
			}
		}

		if (order == nullptr){
			cout << "Work order doesn't exist\n";
		}
	}

	//assign it to a station
	displayWorkstations();
    	int stationID;
    	while (true) {
        	stationID = getInput<int>("\n\nWorkstation ID (0 to cancel): ");
        	if (stationID == 0) {
            		return;
        	}
        	if (!workstations.count(stationID)) {
            		cout << "That workstation does not exist.\n";
        	}
        	else if (!activeStations.count(stationID)) {
            		cout << "That workstation is not operational.\n";
        	}
        	else {
            		break;
        	}
        }

        try{
		order->set_stationID(stationID);
		cout << "Work order assigned successfully\n";
        }
        catch (const invalid_argument& e){
		cout << "Error: " << e.what() << endl;
        }
}

void WorkOrderSystem::updateProductionProgress(){
	displayWorkOrders();

	//copy from last one
	WorkOrder* order = nullptr;
        while (order == nullptr) {
                int orderID = getInput<int>("\n\nWhat work order to assign: ");
                if (orderID == 0) {
                        //cancel if 0
                        return;
                }

                for(WorkOrder& w : workOrders){
                        if (w.get_orderID() == orderID){
                                order = &w;
                        }
                }

                if (order == nullptr){
                        cout << "Work order doesn't exist\n";
                }
        }

	if (order->get_orderStatus() == "Completed" || order->get_orderStatus() == "Cancelled") {
        	cout << "Progress cannot be changed on completed or cancelled orders.\n";
        	return;
    	}
    	if (order->get_stationID() == 0) {
        	cout << "Assign a workstation before recording production.\n";
        	return;
    	}

    	int remaining = order->getRemainingQuantity();
    	cout << "Remaining units: " << remaining << endl;

    	int units;
    	while (true) {
        	units = getInput<int>("Units completed (0 to cancel): ");
        	if (units == 0) {
            		return;
        	}
        	if (units < 0 || units > remaining) {
            		cout << "Enter a number from 1 to " << remaining << ".\n";
        	}
        	else {
            		break;
        	}
    	}

    	try {
        	order->set_completedQuantity(order->get_completedQuantity() + units);

        	if (order->getRemainingQuantity() == 0) {
            		order->set_orderStatus("Completed"); // mark completed if its done weird 
            		cout << "All units produced. Work order marked Completed.\n";
        	}
        	else {
            		if (order->get_orderStatus() == "Pending") {
                		order->set_orderStatus("In Progress");
            		}
            		cout << "Progress updated: " << order->get_completedQuantity() << "/"
                 	<< order->get_orderQuantity() << " units.\n"; 
        	}
    	}
    	catch (const invalid_argument& e) {
        	cout << "Error: " << e.what() << '\n';
    	}
}

void WorkOrderSystem::updateWorkOrderStatus(){
	if (workOrders.empty()) {
        	cout << "There are no work orders.\n";
        	return;
    	}
    	displayWorkOrders();

    	int orderID = getInput<int>("\nWork order ID: ");
    	WorkOrder* order = nullptr;
    	for (WorkOrder& w : workOrders) {
        	if (w.get_orderID() == orderID) {
            		order = &w;
        	}
    	}
    	if (order == nullptr) {
        	cout << "That work order does not exist.\n";
        	return;
    	}
    	if (order->get_orderStatus() == "Completed" || order->get_orderStatus() == "Cancelled") {
        	cout << "Completed or cancelled orders cannot be changed.\n";
        	return;
    	}

	//arrays for the statuses and priorites
    	string statuses[] = {"Pending", "In Progress", "On Hold", "Completed", "Cancelled"};
    	string priorities[] = {"High", "Medium", "Low"};

    	cout << "1. Pending  2. In Progress  3. On Hold  4. Completed  5. Cancelled\n"
         << "6. Change priority\n";
    	int choice = getInput<int>("Choice: ");

    	try {
        	if (choice >= 1 && choice <= 5) {
            		string status = statuses[choice - 1];
            		if (status == "In Progress" && order->get_stationID() == 0) {
                		cout << "Assign a workstation before production begins.\n";
            		}
            		else if (status == "Completed" && order->getRemainingQuantity() > 0) {
                		cout << "Cannot complete: units are still unfinished.\n";
            		}
            		else {
                		order->set_orderStatus(status);
                		cout << "Status changed to " << status << ".\n";
            		}
        	}
        	else if (choice == 6) {
            		int p = getInput<int>("Priority (1. High, 2. Medium, 3. Low): ");
            		if (p >= 1 && p <= 3) {
                		order->set_priority(priorities[p - 1]);
                		cout << "Priority changed to " << priorities[p - 1] << ".\n";
            		}
            		else {
                		cout << "Invalid choice.\n";
            		}
        	}
        	else {
            		cout << "Invalid choice.\n";
        	}
    	}
    	catch (const invalid_argument& e) {
        	cout << "Error: " << e.what() << endl;
    	}
}

void WorkOrderSystem::searchWorkOrders() const{

    	cout << "1. Search by order ID\n2. Search by product name\n";
    	int choice = getInput<int>("Choice: ");
    	int id = 0;
    	string text;
    	if (choice == 1) {
        	id = getInput<int>("Order ID: ");
    	}
    	else if (choice == 2) {
        	text = getInput<string>("Product name: ");
    	}
    	else {
        	cout << "Invalid choice.\n";
        	return;
    	}

    	int found = 0;
    	auto it = workOrders.begin();
    	while (true) {
        	//jump t othe next order that matches
        	it = find_if(it, workOrders.end(), [&](const WorkOrder& w) {
            	if (choice == 1) {
                	return w.get_orderID() == id;
            	}
            	return products.at(w.get_productID()).get_productName().find(text) != string::npos; // checking wether the input matches any product names
            	});
        	if (it == workOrders.end()) {
            	break;
        	}
        	//chtpgt making it look nice
        	cout << it->get_orderID() << " | "
             	<< products.at(it->get_productID()).get_productName() << " | "
             	<< it->get_completedQuantity() << "/" << it->get_orderQuantity() << " | "
             	<< it->get_priority() << " | "
             	<< it->get_orderStatus() << " | Due: "
             	<< it->get_dueDate() << '\n';
        	found++;
        	++it;
    	}

    	if (found == 0) {
        	cout << "No matching work orders.\n";
    	}
}

void WorkOrderSystem::sortWorkOrders(){
	cout << "1. Priority\n2. Due date\n3. Quantity (largest first)\n4. Order ID\n";
    	int choice = getInput<int>("Sort by: ");

    	if (choice == 1) {
        	//high comes first, medium next, low . . . . ,
        	auto rank = [](const string& p) {
            		if (p == "High") {
                		return 0;
            		}
            		if (p == "Medium") {
                		return 1;
            		}
            		return 2;
        	};

        	sort(workOrders.begin(), workOrders.end(), [&](const WorkOrder& a, const WorkOrder& b) {
            		return rank(a.get_priority()) < rank(b.get_priority());
        	});
    	}
    	else if (choice == 2) {
        	//sort by date
        	sort(workOrders.begin(), workOrders.end(), [](const WorkOrder& a, const WorkOrder& b) {
            		return a.get_dueDate() < b.get_dueDate();
        	});
    	}
    	else if (choice == 3) {
        	sort(workOrders.begin(), workOrders.end(), [](const WorkOrder& a, const WorkOrder& b) {
            		return a.get_orderQuantity() > b.get_orderQuantity();
        	});
    	}
    	else if (choice == 4) {
        	sort(workOrders.begin(), workOrders.end(), [](const WorkOrder& a, const WorkOrder& b) {
            	return a.get_orderID() < b.get_orderID();
        	});
    	}
    	else {
        	cout << "Invalid choice.\n";
        	return;
    	}

    	displayWorkOrders();
}

void WorkOrderSystem::filterWorkOrders() const {
    	string statuses[] = {"Pending", "In Progress", "On Hold", "Completed", "Cancelled"};
    	string priorities[] = {"High", "Medium", "Low"};

    	cout << "1. Status\n2. Workstation\n3. Product\n4. Priority\n";
    	int choice = getInput<int>("Filter by: ");
    	string text;
    	int number = 0;

    	if (choice == 1) {
        	cout << "1. Pending  2. In Progress  3. On Hold  4. Completed  5. Cancelled\n";
        	int s = getInput<int>("Status: ");

        	if (s < 1 || s > 5) {
            		cout << "Invalid choice.\n";
            		return;
        	}
        	text = statuses[s - 1];
    	}
    	else if (choice == 2) {
        	displayWorkstations();
        	number = getInput<int>("Workstation ID (0 for unassigned): ");
    	}
   	else if (choice == 3){
        	displayProducts();
       		number = getInput<int>("Product ID: ");
    	}
    	else if (choice == 4) {
        	int p = getInput<int>("Priority (1. High, 2. Medium, 3. Low): ");

        	if (p < 1 || p > 3) {
            		cout << "Invalid choice.\n";
            		return;
        	}
        	text = priorities[p - 1];
    	}
    	else {
        	cout << "Invalid choice.\n";
        	return;
    	}

    	int found = 0;
    	for (const WorkOrder& w : workOrders) {
        	bool match = false;
        	if (choice == 1) {
            		match = w.get_orderStatus() == text;
        	}
        	else if (choice == 2) {
            		match = w.get_stationID() == number;
        	}
        	else if (choice == 3) {
            		match = w.get_productID() == number;
        	}
        	else {
            		match = w.get_priority() == text;
        	}

        	if (match) {
            		cout << w.get_orderID() << " | "
                 	<< products.at(w.get_productID()).get_productName() << " | "
                 	<< w.get_completedQuantity() << "/" << w.get_orderQuantity() << " | "
                 	<< w.get_priority() << " | "
                 	<< w.get_orderStatus() << " | Due: "
                 	<< w.get_dueDate() << '\n';
            		found++;
        	}
    	}

    	if (found == 0) {
        	cout << "No matching work orders.\n";
    	}
}

void WorkOrderSystem::generateReports() const{

	// my brains fried so im just doing what claude tells me to do for this one

	const string report_file = "report.txt";
    	int totalOrders = workOrders.size();
    	int unitsProduced = 0;
    	int unitsRemaining = 0;
    	int totalOrdered = 0;
    	double activeCost = 0.0;
    	map<string, int> statusCounts;
    	map<int, int> stationCounts;

	//ge ttotals
    	for (const WorkOrder& w : workOrders) {
        	statusCounts[w.get_orderStatus()]++;
        	unitsProduced += w.get_completedQuantity();
        	totalOrdered += w.get_orderQuantity();
		// if it's not done yet
        	if (w.isActive()) {
            		unitsRemaining += w.getRemainingQuantity();
            		activeCost += products.at(w.get_productID()).calculateTotalCost(w.get_orderQuantity());
            		if (w.get_stationID() != 0) {
                		stationCounts[w.get_stationID()]++;
            		}
        	}
    	}

	//count high priority orders
    	int incompleteHigh = count_if(workOrders.begin(), workOrders.end(), [](const WorkOrder& w) {
        	return w.get_priority() == "High" && w.isActive();
    	});

    	ofstream output_file(report_file);
    	if (!output_file) {
        	cout << "Could not write " << report_file << '\n';
        	return;
    	}

	//writing the report
    	output_file << "Manufacturing Report\n"
                << "Total orders: " << totalOrders << '\n'
                << "By status:\n";
    	for (const auto& pair : statusCounts) {
        	output_file << "  " << pair.first << ": " << pair.second << '\n';
    	}

    	output_file << "Incomplete high-priority orders: " << incompleteHigh << '\n'
                << "Units produced: " << unitsProduced << '\n'
                << "Units remaining (active): " << unitsRemaining << '\n'
                << "Active orders per station:\n";
    	for (const auto& pair : stationCounts) {
        	output_file << "  " << workstations.at(pair.first).get_stationName()
                    	<< ": " << pair.second << '\n';
    	}

    	output_file << "Active order cost: $" << fixed << setprecision(2) << activeCost << '\n'
                << "Average quantity: " << setprecision(1)
                << static_cast<double>(totalOrdered) / totalOrders << '\n';

    	cout << "Report saved to " << report_file << ".\n";
}

// write to files

void WorkOrderSystem::saveProducts(){
	ofstream output_file(products_file);
    	if(output_file){     // if file opened successfully...
        	output_file << "productID\tproductName\tproductCategory\tproductTime\tcost\n"; // since i skipped this line earlier we have to add it back
        	for(const auto& pair : products){
            		const Product& p = pair.second;
            		output_file << p.get_productID() << '\t'
                		<< p.get_productName() << '\t'
                		<< p.get_productCategory() << '\t'
                		<< p.get_productTime() << '\t'
                		<< fixed << setprecision(2) << p.get_cost() << '\n';
        	}
        	output_file.close();
    	}
}

void WorkOrderSystem::saveWorkstations(){
	ofstream output_file(stations_file);
	if(output_file){
		output_file << "stationID\tstationName\tdepartment\tstatus\n";
		for(const auto& pair : workstations){
			const Workstation& s = pair.second;
			output_file << s.get_stationID() << '\t'
				<< s.get_stationName() << '\t'
				<< s.get_department() << '\t'
				<< s.get_status() << '\n';
		}
		output_file.close();
	}
}

void WorkOrderSystem::saveWorkOrders(){
	ofstream output_file(orders_file);
	if(output_file){
		output_file << "orderID\tproductID\torderQuantity\tcompletedQuantity\tpriority\torderStatus\tstationID\tdueDate\n";
		for(const auto& order : workOrders){
			output_file << order.get_orderID() << '\t'
				<< order.get_productID() << '\t'
				<< order.get_orderQuantity() << '\t'
				<< order.get_completedQuantity() << '\t'
				<< order.get_priority() << '\t'
				<< order.get_orderStatus() << '\t'
				<< order.get_stationID() << '\t'
				<< order.get_dueDate() << '\n';
		}
		output_file.close();
	}
}

void WorkOrderSystem::saveData(){
	saveProducts();
	saveWorkstations();
	saveWorkOrders();
	cout << "Data saved successfully\n";
}





