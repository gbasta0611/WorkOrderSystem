#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <string>
#include <map>
#include <algorithm>
#include <set>
#include <vector>
#include <sstream>
#include "workorders.h"
// just including everything i could think of but i dont need it cuz its my main but ok

using namespace std;

//had claude make a display menu function
void showMenu() {
    cout << "\n===== Manufacturing Work Order System =====\n"
         << " 1. View work orders\n"
         << " 2. View products\n"
         << " 3. View workstations\n"
         << " 4. Create work order\n"
         << " 5. Assign work order\n"
         << " 6. Update production progress\n"
         << " 7. Update status or priority\n"
         << " 8. Search work orders\n"
         << " 9. Sort work orders\n"
         << "10. Filter work orders\n"
         << "11. Generate reports\n"
         << "12. Save data\n"
         << "13. Save and exit\n"
         << "Choice: ";
}

int main(){
	WorkOrderSystem system;
    	system.loadData();

    	int choice = 0;
    	while (choice != 13){
		showMenu();

		if (!(cin >> choice)) {//if user didn't type a number
            		if (cin.eof()) {
                		break;
            		}
            		cin.clear();
            		choice = 0;
        	}
       	 	cin.ignore(1000, '\n');

	//ai made the switch case too for the menu display
	switch (choice) {
            	case 1: system.displayWorkOrders(); break;
        	case 2: system.displayProducts(); break;
            	case 3: system.displayWorkstations(); break;
            	case 4: system.createWorkOrder(); break;
            	case 5: system.assignWorkOrder(); break;
            	case 6: system.updateProductionProgress(); break;
            	case 7: system.updateWorkOrderStatus(); break;
            	case 8: system.searchWorkOrders(); break;
            	case 9: system.sortWorkOrders(); break;
            	case 10: system.filterWorkOrders(); break;
            	case 11: system.generateReports(); break;
            	case 12: system.saveData(); break;
            	case 13:
                system.saveData();
                cout << "Goodbye!\n";
                break;
            default: cout << "Invalid choice.\n";
        }
    	}
}
