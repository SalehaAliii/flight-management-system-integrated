#ifndef FLIGHTBST_H
#define FLIGHTBST_H
#include<iostream>
#include<fstream>
#include<sstream>
#include<ctime>
#include<string>
using namespace std;
const int MAX_DESTINATIONS = 100;
enum RelationType
{
LESS,
GREATER,
EQUAL
};
// Holds the details of one flight
struct Flight
{
int flight_id;
string source;
string destination;
string airline;
string departure_time;
string arrival_time;
string duration;
int price;
string status;
int delay_minutes;
int priority_score;
void updatePriorityScore()
{
int base = 0;
if (status == "Emergency")
base = 300;
else if (status == "Delayed")
base = 200;
else if (status == "Scheduled")
base = 100;
priority_score = base + delay_minutes;
if (status == "Landed" ||
status == "Cancelled" ||
status == "Departed")
{
priority_score = 0;
}
}
bool operator>(const Flight& other) const
{
if (priority_score != other.priority_score)
return priority_score > other.priority_score;
if (departure_time != other.departure_time)
return departure_time < other.departure_time;
return flight_id < other.flight_id;
}
bool operator<(const Flight& other) const
{
if (priority_score != other.priority_score)
return priority_score < other.priority_score;
if (departure_time != other.departure_time)
return departure_time > other.departure_time;
return flight_id > other.flight_id;
}
void Printflights()
{
cout << flight_id << "-";
cout << source << "-";
cout << destination << "-";
cout << airline << "-";
cout << departure_time << "-";
cout << arrival_time << "-";
cout << duration << "-";
cout << price << "-";
cout << status << "-";
cout << delay_minutes << "-";
cout << priority_score << endl;
}
};
// Each BST node stores a flight and its links
struct Node
{
Flight data;
Node* left;
Node* right;
Node* p;
Node(Flight f)
{
data = f;
left = nullptr;
right = nullptr;
p = nullptr;
}
};
// Stores a flight and its adjusted departure time
class ItemType
{
private:
Node* flight;
int adjusted_h;
int adjusted_m;
public:
ItemType();
void Initialize(Node* f, int hour, int minute);
RelationType ComparedTo(ItemType temp_item) const;
void Print() const;
int get_adjusted_h() const;
};
ItemType::ItemType()
{
flight = nullptr;
adjusted_h = 0;
adjusted_m = 0;
}
void ItemType::Initialize(Node* f, int hour, int minute)
{
flight = f;
adjusted_h = hour;
adjusted_m = minute;
}
void ItemType::Print() const
{
flight->data.Printflights();
}
int ItemType::get_adjusted_h() const
{
return adjusted_h;
}
RelationType ItemType::ComparedTo(ItemType temp_item) const
{
if (adjusted_h < temp_item.adjusted_h)
return LESS;
if (adjusted_h > temp_item.adjusted_h)
return GREATER;
if (adjusted_m < temp_item.adjusted_m)
return LESS;
if (adjusted_m > temp_item.adjusted_m)
return GREATER;
if (flight->data.flight_id < temp_item.flight->data.flight_id)
return LESS;
if (flight->data.flight_id > temp_item.flight->data.flight_id)
return GREATER;
return EQUAL;
}
class NodeType
{
public:
ItemType info;
NodeType* next;
};
// Keeps time range results in sorted order
class SortedType
{
private:
NodeType* listdata;
int length;
NodeType* current_loc;
public:
SortedType()
{
length = 0;
listdata = nullptr;
current_loc = nullptr;
}
~SortedType()
{
MakeEmpty();
}
int LengthIs() const
{
return length;
}
void MakeEmpty()
{
NodeType* temp_ptr;
while (listdata != nullptr)
{
temp_ptr = listdata;
listdata = listdata->next;
delete temp_ptr;
}
length = 0;
current_loc = nullptr;
}
void InsertItem(ItemType item)
{
NodeType* newnode;
NodeType* pred_loc;
NodeType* location;
location = listdata;
pred_loc = nullptr;
while (location != nullptr &&
location->info.ComparedTo(item) == LESS)
{
pred_loc = location;
location = location->next;
}
newnode = new NodeType;
newnode->info = item;
if (pred_loc == nullptr)
{
newnode->next = listdata;
listdata = newnode;
}
else
{
newnode->next = location;
pred_loc->next = newnode;
}
length++;
}
void ResetList()
{
current_loc = nullptr;
}
void GetNextItem(ItemType& item)
{
if (current_loc == nullptr)
current_loc = listdata;
else
current_loc = current_loc->next;
if (current_loc != nullptr)
item = current_loc->info;
}
};
void insert_range_flights(
Node* current,
SortedType& range_list,
int current_hr,
int current_min,
int range_hours)
{
if (current == nullptr)
return;
insert_range_flights(
current->left,
range_list,
current_hr,
current_min,
range_hours
);
int dep_hour, dep_minute;
char separator;
stringstream ss(current->data.departure_time);
ss >> dep_hour >> separator >> dep_minute;
if (dep_hour < current_hr ||
(dep_hour == current_hr && dep_minute < current_min))
{
dep_hour += 24;
}
int end_hour = current_hr + range_hours;
if (dep_hour < end_hour ||
(dep_hour == end_hour && dep_minute <= current_min))
{
ItemType item;
item.Initialize(current, dep_hour, dep_minute);
range_list.InsertItem(item);
}
insert_range_flights(
current->right,
range_list,
current_hr,
current_min,
range_hours
);
}
// Handles flight records using a binary search tree
class fms
{
public:
Node* root;
fms()
{
root = nullptr;
}
~fms();
Node* search_flight(Node* x, int y);
Node* Minimum(Node* x);
Node* Maximum(Node* x);
Node* Successor(Node* x);
bool insert_flight(Node* x);
void transplant(Node* x, Node* y);
void delete_flight(Node* x);
void inorder(Node* x);
void load_flights();
void save_flight(Node* x);
void save_flight_recursive(Node* x, fstream& file);
void calculate_eta(Node* flight_node);
void calculate_eta_all(Node* x);
void range_flights_monitor();
void destroy_tree(Node* x);
void flights_in_range(Node* x, int low, int high);
void display_flight_range(int low, int high);
void count_destinations(
Node* x,
string destinations[],
int counts[],
int& size
);
void display_count_per_destination();
Flight* getFlight(int id);
void collect_waiting_helper(
Node* x,
Flight* waiting[],
int& size,
int capacity
);
void collect_waiting_flights(
Flight* waiting[],
int& size,
int capacity
);
void ShowWaitingFlights(string source, string destination);
};
Node* fms::search_flight(Node* x, int k)
{
if (x == nullptr || k == x->data.flight_id)
return x;
if (k < x->data.flight_id)
return search_flight(x->left, k);
else
return search_flight(x->right, k);
}
Flight* fms::getFlight(int id)
{
Node* result = search_flight(root, id);
if (result == nullptr)
return nullptr;
return &result->data;
}
Node* fms::Minimum(Node* x)
{
if (x == nullptr)
return nullptr;
while (x->left != nullptr)
x = x->left;
return x;
}
Node* fms::Maximum(Node* x)
{
if (x == nullptr)
return nullptr;
while (x->right != nullptr)
x = x->right;
return x;
}
Node* fms::Successor(Node* x)
{
if (x == nullptr)
return nullptr;
if (x->right != nullptr)
return Minimum(x->right);
Node* y = x->p;
while (y != nullptr && x == y->right)
{
x = y;
y = y->p;
}
return y;
}
// Inserts a flight according to its ID.
bool fms::insert_flight(Node* z)
{
Node* y = nullptr;
Node* x = root;
z->data.updatePriorityScore();
while (x != nullptr)
{
y = x;
if (z->data.flight_id == x->data.flight_id)
{
cout << "Flight ID: " << z->data.flight_id
<< " already exists. Flight not added.\n";
delete z;
return false;
}
if (z->data.flight_id < x->data.flight_id)
x = x->left;
else
x = x->right;
}
z->p = y;
if (y == nullptr)
root = z;
else if (z->data.flight_id < y->data.flight_id)
y->left = z;
else
y->right = z;
return true;
}
void fms::transplant(Node* u, Node* v)
{
if (u->p == nullptr)
root = v;
else if (u == u->p->left)
u->p->left = v;
else
u->p->right = v;
if (v != nullptr)
v->p = u->p;
}
// Removes a flight while maintaining the BST links.
void fms::delete_flight(Node* z)
{
if (z == nullptr)
return;
Node* y;
if (z->left == nullptr)
transplant(z, z->right);
else if (z->right == nullptr)
transplant(z, z->left);
else
{
y = Minimum(z->right);
if (y->p != z)
{
transplant(y, y->right);
y->right = z->right;
y->right->p = y;
}
transplant(z, y);
y->left = z->left;
y->left->p = y;
}
delete z;
}
void fms::inorder(Node* x)
{
if (x != nullptr)
{
inorder(x->left);
x->data.Printflights();
inorder(x->right);
}
}
void fms::flights_in_range(Node* x, int low, int high)
{
if (x == nullptr)
return;
if (x->data.flight_id > low)
flights_in_range(x->left, low, high);
if (x->data.flight_id >= low &&
x->data.flight_id <= high)
{
x->data.Printflights();
}
if (x->data.flight_id < high)
flights_in_range(x->right, low, high);
}
void fms::display_flight_range(int low, int high)
{
if (low > high)
{
cout << "Invalid ID range.\n";
return;
}
cout << "\nFlights in ID Range "
<< low << " to " << high << ":\n";
flights_in_range(root, low, high);
}
void fms::count_destinations(
Node* x,
string destinations[],
int counts[],
int& size)
{
if (x == nullptr)
return;
count_destinations(x->left, destinations, counts, size);
string destination = x->data.destination;
int i = 0;
while (i < size && destinations[i] != destination)
i++;
if (i == size)
{
if (size < MAX_DESTINATIONS)
{
destinations[size] = destination;
counts[size] = 1;
size++;
}
}
else
{
counts[i]++;
}
count_destinations(x->right, destinations, counts, size);
}
void fms::display_count_per_destination()
{
string destinations[MAX_DESTINATIONS];
int counts[MAX_DESTINATIONS];
int size = 0;
count_destinations(root, destinations, counts, size);
if (size == 0)
{
cout << "No flight records available.\n";
return;
}
cout << "\nFlights per Destination:\n";
for (int i = 0; i < size; i++)
{
cout << destinations[i]
<< " : "
<< counts[i]
<< " flights" << endl;
}
}
void fms::collect_waiting_helper(
Node* x,
Flight* waiting[],
int& size,
int capacity)
{
if (x == nullptr)
return;
collect_waiting_helper(x->left, waiting, size, capacity);
if (x->data.status == "Scheduled" ||
x->data.status == "Delayed" ||
x->data.status == "Emergency")
{
if (size < capacity)
{
waiting[size] = &x->data;
size++;
}
}
collect_waiting_helper(x->right, waiting, size, capacity);
}
void fms::collect_waiting_flights(
Flight* waiting[],
int& size,
int capacity)
{
size = 0;
collect_waiting_helper(root, waiting, size, capacity);
}
void fms::ShowWaitingFlights(string source, string destination)
{
Node* stack[200];
int top = -1;
Node* current = root;
bool found = false;
while (current != nullptr || top >= 0)
{
while (current != nullptr)
{
stack[++top] = current;
current = current->left;
}
current = stack[top--];
if (current->data.source == source &&
current->data.destination == destination &&
(current->data.status == "Scheduled" ||
current->data.status == "Delayed" ||
current->data.status == "Emergency"))
{
cout << " Flight " << current->data.flight_id
<< " (" << current->data.status << ")\n";
found = true;
}
current = current->right;
}
if (!found)
cout << " No waiting flights on this leg\n";
}
// Reads flight records from the data file.
void fms::load_flights()
{
fstream file("flights.txt", ios::in);
if (!file.is_open())
{
cout << "Unable to open flights.txt\n";
return;
}
destroy_tree(root);
root = nullptr;
string line;
getline(file, line);
int loaded = 0;
while (getline(file, line))
{
if (line.empty())
continue;
stringstream ss(line);
string Flight_ID, Source, Destination, Airline;
string Departure_Time, Arrival_Time, Flight_Duration;
string Ticket_Price, Status, Delay, Score;
getline(ss, Flight_ID, ',');
getline(ss, Source, ',');
getline(ss, Destination, ',');
getline(ss, Airline, ',');
getline(ss, Departure_Time, ',');
getline(ss, Arrival_Time, ',');
getline(ss, Flight_Duration, ',');
getline(ss, Ticket_Price, ',');
getline(ss, Status, ',');
getline(ss, Delay, ',');
getline(ss, Score, ',');
if (Flight_ID.empty() || Delay.empty() || Score.empty())
continue;
Flight f;
f.flight_id = stoi(Flight_ID);
f.source = Source;
f.destination = Destination;
f.airline = Airline;
f.departure_time = Departure_Time;
f.arrival_time = Arrival_Time;
f.duration = Flight_Duration;
f.price = stoi(Ticket_Price);
f.status = Status;
f.delay_minutes = stoi(Delay);
f.priority_score = stoi(Score);
f.updatePriorityScore();
Node* newnode = new Node(f);
if (insert_flight(newnode))
loaded++;
}
file.close();
cout << loaded << " flights loaded successfully.\n";
}
// Saves the current BST records to the data file
void fms::save_flight(Node* x)
{
fstream file("flights.txt", ios::out);
if (!file.is_open())
{
cout << "Unable to save flights.txt\n";
return;
}
file << "Flight_ID,Source,Destination,Airline,"
<< "Departure_Time,Arrival_Time,Duration,"
<< "Ticket_Price,Status,Delay,Score\n";
save_flight_recursive(x, file);
file.close();
}
void fms::save_flight_recursive(Node* x, fstream& file)
{
if (x != nullptr)
{
save_flight_recursive(x->left, file);
file << x->data.flight_id << ",";
file << x->data.source << ",";
file << x->data.destination << ",";
file << x->data.airline << ",";
file << x->data.departure_time << ",";
file << x->data.arrival_time << ",";
file << x->data.duration << ",";
file << x->data.price << ",";
file << x->data.status << ",";
file << x->data.delay_minutes << ",";
file << x->data.priority_score << endl;
save_flight_recursive(x->right, file);
}
}
// Calculates the estimated arrival time of a flight
void fms::calculate_eta(Node* flight_node)
{
if (flight_node == nullptr)
{
cout << "Flight not found." << endl;
return;
}
int dep_hour, dep_min, dur_hour, dur_min;
int scheduled_hour, scheduled_min;
string temp_hour, temp_min;
stringstream ss(flight_node->data.departure_time);
getline(ss, temp_hour, ':');
getline(ss, temp_min);
dep_hour = stoi(temp_hour);
dep_min = stoi(temp_min);
stringstream ss1(flight_node->data.duration);
getline(ss1, temp_hour, ':');
getline(ss1, temp_min);
dur_hour = stoi(temp_hour);
dur_min = stoi(temp_min);
stringstream ss2(flight_node->data.arrival_time);
getline(ss2, temp_hour, ':');
getline(ss2, temp_min);
scheduled_hour = stoi(temp_hour);
scheduled_min = stoi(temp_min);
int total_min = dep_min + dur_min;
int remaining_min = total_min % 60;
int extra_hour = total_min / 60;
int total_hour = dep_hour + dur_hour + extra_hour;
bool eta_next_day = (total_hour >= 24);
bool scheduled_next_day =
(scheduled_hour < dep_hour ||
(scheduled_hour == dep_hour && scheduled_min < dep_min));
int ETA_hour = total_hour % 24;
cout << "\nEstimated Arrival Time: ";
if (ETA_hour < 10)
cout << "0";
cout << ETA_hour << ":";
if (remaining_min < 10)
cout << "0";
cout << remaining_min << endl;
if (eta_next_day && !scheduled_next_day)
cout << "ETA Status: Delayed" << endl;
else if (!eta_next_day && scheduled_next_day)
cout << "ETA Status: Early" << endl;
else if (ETA_hour < scheduled_hour)
cout << "ETA Status: Early" << endl;
else if (ETA_hour > scheduled_hour)
cout << "ETA Status: Delayed" << endl;
else if (remaining_min < scheduled_min)
cout << "ETA Status: Early" << endl;
else if (remaining_min > scheduled_min)
cout << "ETA Status: Delayed" << endl;
else
cout << "ETA Status: On-Time" << endl;
}
void fms::calculate_eta_all(Node* x)
{
if (x == nullptr)
return;
calculate_eta_all(x->left);
cout << "\nFlight ID: " << x->data.flight_id;
calculate_eta(x);
calculate_eta_all(x->right);
}
// Displays flights departing within the selected time range.
void fms::range_flights_monitor()
{
time_t now = time(nullptr);
tm local_time;
localtime_s(&local_time, &now);
int current_hr = local_time.tm_hour;
int current_min = local_time.tm_min;
int range_hours;
cout << "\nEnter range in hours (1-24): ";
cin >> range_hours;
if (range_hours < 1 || range_hours > 24)
{
cout << "\nInvalid range.\n";
return;
}
SortedType range_list;
insert_range_flights(
root,
range_list,
current_hr,
current_min,
range_hours
);
if (range_list.LengthIs() == 0)
{
cout << endl << "No flights found in this time range." << endl;
range_list.MakeEmpty();
return;
}
cout << "\n FLIGHTS IN TIME RANGE \n";
ItemType item;
range_list.ResetList();
int previous_day = -1;
for (int i = 0; i < range_list.LengthIs(); i++)
{
range_list.GetNextItem(item);
int current_day = item.get_adjusted_h() / 24;
if (current_day != previous_day)
{
if (current_day == 0)
cout << endl << " TODAY " << endl;
else
cout << endl << " TOMORROW " << endl;
previous_day = current_day;
}
item.Print();
}
range_list.MakeEmpty();
}
void fms::destroy_tree(Node* x)
{
if (x == nullptr)
return;
destroy_tree(x->left);
destroy_tree(x->right);
delete x;
}
fms::~fms()
{
destroy_tree(root);
root = nullptr;
}
#endif
