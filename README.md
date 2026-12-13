# Manufacturing Work Order System

## Project overview

A console application for production managers at a manufacturing company. Production requests used to be tracked in spreadsheets and handwritten schedules, which made it hard to see which orders were urgent, which workstations were available and whether production goals were being met. This program lets a manager create work orders, assign them to workstations, track progress and generate reports.

## Application features

- View work orders, products and workstations in formatted tables
- Create a work order for an existing product
- Assign a work order to an operational workstation
- Record production progress (units completed)
- Change a work order's status or priority
- Search work orders by ID or by product name
- Sort work orders by priority, due date, quantity or ID
- Filter work orders by status, workstation, product or priority
- Generate a summary report saved to `report.txt`
- Save all changes to the data files (also happens on exit)

**Business rules enforced**
- Work order IDs are unique, and every order must reference an existing product
- Quantity ordered must be greater than zero, and completed units cannot exceed it
- Only operational workstations can be assigned, and a station is required before production starts
- An order can only be marked Completed when every unit is finished
- Completed and cancelled orders are kept for reporting and cannot be changed

## Technologies and technical concepts

- C++17 on Linux, compiled with g++
- Object-oriented programming: four classes (`Product`, `WorkOrder`, `Workstation`, `WorkOrderSystem`) with constructors, private data, getters and setters, `const` member functions and a separate header and implementation file
- STL containers: `map`, `vector` and `set`
- STL algorithms: `find_if`, `sort` and `count_if`
- A function template, `getInput<T>`, used with both `int` and `string`
- Exception handling: setters throw `invalid_argument` for invalid data
- File input and output with tab-separated text files

## Compilation and usage

**Files**
- `workorders.h`, `workorders.cpp` and `main.cpp`
- Data files in the same folder you run the program from: `products.txt`, `workstations.txt` and `workorders.txt`

Each data file is tab-separated with a header row on the first line:

| File | Columns |
|---|---|
| `products.txt` | productID, productName, productCategory, productTime, cost |
| `workstations.txt` | stationID, stationName, department, status |
| `workorders.txt` | orderID, productID, orderQuantity, completedQuantity, priority, orderStatus, stationID, dueDate |

A `stationID` of 0 on a work order means it is not assigned yet.

**Compile and run**

```
g++ -std=c++17 -Wall -Wextra main.cpp workorders.cpp -o manufacturing
./manufacturing
```

Pick options from the numbered menu. Choose 0 to save and exit. Option 11 writes the report to `report.txt`.

## Data structure and algorithm decisions

**Containers**
- `map<int, Product> products` and `map<int, Workstation> workstations`: records are looked up by their unique ID, and a map makes that fast (O(log n)) and prevents duplicate keys. A work order finds its product with `products.at(productID)`.
- `vector<WorkOrder> workOrders`: orders are displayed, sorted, filtered and added to the end, which is what a vector is best at. It also keeps the order of the records for saving.
- `set<int> activeStations`: holds the IDs of operational workstations. A set stores each ID once, and `count()` (O(log n)) quickly checks whether a station can accept work.
- Two temporary maps in the report (`map<string, int>` and `map<int, int>`) count orders per status and active orders per workstation.

**Algorithms**
- `find_if` (O(n)) searches for work orders that match an ID or product name.
- `sort` (O(n log n)) orders the work orders, using a lambda for each sort field.
- `count_if` (O(n)) counts incomplete high-priority orders.

**Template**
- `getInput<T>` reads and validates any input type, retrying until the user enters a valid value. One function replaces separate `int` and `string` input code.

**Wrote this but it looked really bad so i had ai make it look presnetable i dont know how to make readme's look good on here.**
