#include <iostream>
#include <string>
#include <limits>
using namespace std;
#include "FlightBST.h"
#include "FlightQueue.h"
#include "AirportGraph.h"
class FlightManagementSystem
{
private:
fms bst;
FMS priorityQueue;
Graph network;
public:
FlightManagementSystem()
{
}
void loadData()
{
cout << "\nLoading flight records...\n";
bst.load_flights();
network.loadRoutes();
cout << "\nRebuilding waiting queue...\n";
Flight* waiting[100];
int size = 0;
bst.collect_waiting_flights(waiting, size, 100);
int loaded = 0;
for (int i = 0; i < size && loaded < 10; i++)
{
if (priorityQueue.register_flight(waiting[i]))
loaded++;
}
cout << "\nWaiting queue rebuilt\n";
cout << "Flights considered: " << loaded << endl;
}
void saveData()
{
cout << "\nSaving flight records...\n";
bst.save_flight(bst.root);
network.saveRoutes();
cout << "Data saved successfully\n";
}
void addFlight()
{
Flight f;
cout << "\nEnter Flight ID: ";
cin >> f.flight_id;
cout << "Enter Source: ";
cin >> f.source;
cout << "Enter Destination: ";
cin >> f.destination;
cout << "Enter Airline: ";
cin >> f.airline;
cout << "Enter Departure Time (HH:MM): ";
cin >> f.departure_time;
cout << "Enter Arrival Time (HH:MM): ";
cin >> f.arrival_time;
cout << "Enter Duration (HH:MM): ";
cin >> f.duration;
cout << "Enter Ticket Price: ";
cin >> f.price;
cout << "Enter Status "
<< "(Scheduled/Delayed/Emergency/Landed/Cancelled/Departed): ";
cin >> f.status;
cout << "Enter Delay Minutes: ";
cin >> f.delay_minutes;
f.priority_score = 0;
if (!network.hasDirectRoute(f.source, f.destination))
{
cout << "No direct route exists. Flight not added\n";
cout << "Suggested connecting route:\n";
network.fewestStopsRoute(f.source, f.destination, &bst);
return;
}
Node* newNode = new Node(f);
if (bst.insert_flight(newNode))
{
Flight* flight = bst.getFlight(f.flight_id);
if (flight == nullptr) return;
if (flight->status == "Scheduled" ||
flight->status == "Delayed" ||
flight->status == "Emergency")
{
if (!priorityQueue.register_flight(flight))
{//incase a flight was inserted but pq is full toh that flight
//would be deleted to mainatain consistency
Node* inserted = bst.search_flight(bst.root, f.flight_id);
bst.delete_flight(inserted);
cout << "Flight addition cancelled; BST record rolled back\n";
return;
}
}
cout << "\nFlight added successfully\nn";
}
}
void searchFlight()
{
int id;
cout << "\nEnter Flight ID: ";
cin >> id;
Node* result = bst.search_flight(bst.root, id);
if (result == nullptr)
{
cout << "\nFlight not found.\n";
}
else
{
cout << "\nFlight Found:\n";
result->data.Printflights();
}
}
void cancelFlight()
{
int id;
cout << "\nEnter Flight ID to cancel: ";
cin >> id;
Node* result = bst.search_flight(bst.root, id);
if (result == nullptr)
{
cout << "\nFlight not found\n";
return;
}
priorityQueue.remove_from_heap(id);// removes the flight from pq
bst.delete_flight(result);// n then deletes its record form bst
cout << "\nFlight cancelled successfully\n";//removed from both bcz cancelling a flight
//should remove it from complete dataabse
}
void displayFlights()
{
if (bst.root == nullptr)
{
cout << "\nNo flights available\n";
return;
}
cout << "\nALL FLIGHT RECORDS\n";
bst.inorder(bst.root);
}
void searchRange()
{ //displays flights whose ids fall within a given range for eg 201-205 id wali sari
int low, high;
cout << "\nEnter starting Flight ID: ";
cin >> low;
cout << "Enter ending Flight ID: ";
cin >> high;
bst.display_flight_range(low, high);
}
void countDestinations()
{ //counts har des ke paas kitni flights hein, depends on loaded records
bst.display_count_per_destination();
}
void registerFlight()
{//retrieves an existing flight form the bst n passes its ptr to pq
int id;
cout << "\nEnter Flight ID: ";
cin >> id;
Flight* flight = bst.getFlight(id);
if (flight == nullptr)
{
cout << "\nFlight not found in BST\n";
return;
}
priorityQueue.register_flight(flight);
}
void manageNetwork()
{
int option;
cout << "\n1. Add Airport\n";
cout << "2. Add Route\n";
cout << "3. Display Airport Network\n";
cout << "Enter option: ";
cin >> option;
if (option == 1)
{
string name;
cout << "Enter Airport Name: ";
cin >> name;
network.addAirport(name);
}
else if (option == 2)
{
string source, destination;
int distance;
cout << "Enter Source Airport: ";
cin >> source;
cout << "Enter Destination Airport: ";
cin >> destination;
cout << "Enter Distance in KM: ";
cin >> distance;
network.addRoute(
source,
destination,
distance
);
}
else if (option == 3)
{
network.displayNetwork();
}
else
{
cout << "\nInvalid option\n";
}
}
void menu()
{
int choice;
do
{
cout << "\nFLIGHT MANAGEMENT SYSTEM\n";
cout << "\nFLIGHT RECORDS (BST)\n";
cout << "1. Add Flight\n";
cout << "2. Search Flight\n";
cout << "3. Cancel Flight\n";
cout << "4. Display All Flights\n";
cout << "5. Search Flights by ID Range\n";
cout << "6. Count Flights by Destination\n";
cout << "\nPRIORITY QUEUE (HEAP)\n";
cout << "7. Register Waiting Flight\n";
cout << "8. View Next Flight\n";
cout << "9. Clear Flight for Takeoff\n";
cout << "10. Declare Emergency\n";
cout << "11. Report Flight Delay\n";
cout << "12. Display Departure Board\n";
cout << "\nAIRPORT NETWORK (GRAPH)\n";
cout << "13. Add Airport / Route / Display Network\n";
cout << "14. Find Reachable Airports (BFS)\n";
cout << "15. Find Routes Between Airports\n";
cout << "16. Surprise Feature\n";
cout << "\n0. Save and Exit\n";
cout << "\nEnter your choice: ";
if (!(cin >> choice))
{ // this prevents invalid input from breaking the menu
cin.clear(); //clears the error state of input stream
cin.ignore(numeric_limits<streamsize>::max(),'\n');//discards the invalid input
//remaining in input buffer until newline
cout << "\nInvalid input. Enter a number.\n";
continue;
}
switch (choice)
{
case 1:
addFlight();
break;
case 2:
searchFlight();
break;
case 3:
cancelFlight();
break;
case 4:
displayFlights();
break;
case 5:
searchRange();
break;
case 6:
countDestinations();
break;
case 7:
registerFlight();
break;
case 8:
priorityQueue.view_next_flight();
break;
case 9:
priorityQueue.clear_flight();
break;
case 10:
{
int id;
cout << "Enter Flight ID: ";
cin >> id;
priorityQueue.declare_emergency(id);
break;
}
case 11:
{
int id, minutes;
cout << "Enter Flight ID: ";
cin >> id;
cout << "Enter additional delay minutes: ";
cin >> minutes;
priorityQueue.report_delay(id, minutes);
break;
}
case 12:
priorityQueue.display_board();
break;
case 13:
manageNetwork();
break;
case 14:
{
string start;
cout << "Enter Starting Airport: ";
cin >> start;
network.BFS(start);
break;
}
case 15:
{
int option;
string source, destination;
cout << "\n1. Fewest-Stops Route \n";
cout << "2. All Possible Routes \n";
cout << "Enter option: ";
cin >> option;
cout << "Enter Source Airport: ";
cin >> source;
cout << "Enter Destination Airport: ";
cin >> destination;
if (option == 1)
{
network.fewestStopsRoute(source,destination,&bst);
}
else if (option == 2)
{
network.allPossibleRoutes(source,destination);
}
else
{
cout << "\nInvalid option.\n";
}
break;
}
case 0:
saveData();
cout << "\nExiting Flight Management System\n";
break;
case 16:
{
bst.range_flights_monitor();
break;
}
default:
cout << "\nInvalid choice. Try again\n";
}
} while (choice != 0);
}
};
int main()
{
FlightManagementSystem system;
system.loadData();
system.menu();
return 0;
}
