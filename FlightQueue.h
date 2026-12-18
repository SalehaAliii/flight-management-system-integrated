#pragma once
#include "FlightBST.h"
#include <iostream>
#include <climits>
using namespace std;
const int max_flights = 10;
class max_heap
{
private:
Flight* A[max_flights];
int length;
int heapsize;
public:
max_heap()
{
heapsize = 0;
length = 0;
}
void max_heapify(int i);
int left(int i);
int right(int i);
int parent(int i);
void swap(int a, int b);
void build_max_heap();
void heapsort();
Flight* heap_extract_max();
void heap_increase_key(int i, int key);
bool max_heap_insert(Flight* key);
Flight* maximum();
int find_index(int id);
Flight* value(int i);
bool remove_flight(int id);
};
void max_heap::max_heapify(int i)
{
int l = left(i);
int r = right(i);
int largest = i;
if (l < heapsize && *A[l] > *A[largest])
{
largest = l;
}
if (r < heapsize && *A[r] > *A[largest])
{
largest = r;
}
if (largest != i)
{
swap(i, largest);
max_heapify(largest);
}
}
int max_heap::left(int i)
{
return (2 * i) + 1;
}
int max_heap::right(int i)
{
return (2 * i) + 2;
}
int max_heap::parent(int i)
{
return (i - 1) / 2;
}
void max_heap::swap(int a, int b)
{
Flight* c = A[a];
A[a] = A[b];
A[b] = c;
}
void max_heap::build_max_heap()
{
heapsize = length;
for (int i = (heapsize / 2) - 1; i >= 0; i--)
max_heapify(i);
}
void max_heap::heapsort()
{
build_max_heap();
for (int i = length - 1; i >= 1; i--)
{
swap(0, i);
heapsize = heapsize - 1;
max_heapify(0);
}
}
Flight* max_heap::maximum()
{
if (heapsize == 0)
return NULL;
return A[0];
}
Flight* max_heap::heap_extract_max()
{
if (heapsize == 0)
{
cout << "Heap is empty";
return NULL;
}
Flight* max = A[0];
A[0] = A[heapsize - 1];
heapsize--;
length--;
if (heapsize > 0)
max_heapify(0);
return max;
}
void max_heap::heap_increase_key(int i, int key)
{
if (A[i]->priority_score > key)
{
cout << "New key is too small";
return;
}
A[i]->priority_score = key;
while (i > 0 && *A[parent(i)] < *A[i])
{
swap(i, parent(i));
i = parent(i);
}
}
bool max_heap::max_heap_insert(Flight* key)
{
for (int i = 0; i < heapsize; i++)
{
if (A[i]->flight_id == key->flight_id)
{
cout << "Flight ID " << key->flight_id
<< " already exists so flight not added" << endl;
return false;
}
}
if (heapsize == max_flights)
{
cout << "queue is full so flight not added" << endl;
return false;
}
heapsize++;
length++;
A[heapsize - 1] = key;
int old_score = key->priority_score;
//new element is assigned the smallest integer priority
key->priority_score = INT_MIN;
//then hik increases it to its actual pscore n moves it upwards
heap_increase_key(heapsize - 1, old_score);
return true;
}
int max_heap::find_index(int id)
{
for (int i = 0; i < heapsize; i++)
{
if (A[i]->flight_id == id)
return i;
}
return -1;
}
Flight* max_heap::value(int i)
{
return A[i];
}
bool max_heap::remove_flight(int id)
{
int i = find_index(id);
if (i == -1)
return false;
A[i] = A[heapsize - 1];
heapsize--;
length--;
if (i < heapsize)
{
if (i > 0 && *A[i] > *A[parent(i)])
{
while (i > 0 && *A[i] > *A[parent(i)])
{
swap(i, parent(i));
i = parent(i);
}
}
else
{
max_heapify(i);
}
}
return true;
}
class FMS
{
max_heap heap;
int count;
public:
FMS()
{
count = 0;
}
int calculate_priority(Flight f);
bool add_to_heap(Flight* f);
bool register_flight(Flight* f);
bool remove_from_heap(int id);
void view_next_flight();
void clear_flight();
void declare_emergency(int id);
void report_delay(int id, int minutes);
void display_board();
};
int FMS::calculate_priority(Flight f)
{
int base = 100;
if (f.status == "Emergency")
base = 300;
else if (f.status == "Delayed")
base = 200;
return base + f.delay_minutes;
}
bool FMS::add_to_heap(Flight* f)
{
f->priority_score = calculate_priority(*f);
if (!heap.max_heap_insert(f))
return false;
count++;
return true;
}
bool FMS::register_flight(Flight* f)
{
if (f->status != "Scheduled" &&
f->status != "Delayed" &&
f->status != "Emergency")
{
cout << "Invalid waiting flight status" << endl;
return false;
}
if (f->status == "Scheduled")
f->delay_minutes = 0;
if (f->delay_minutes < 0 || f->delay_minutes > 99)
{
cout << "Delay minutes must be between 0 and 99" << endl;
return false;
}
if (f->status == "Delayed" && f->delay_minutes == 0)
{
cout << "Delayed flight must have at least 1 delay minute" << endl;
return false;
}
if (add_to_heap(f))
{
cout << "flight registered successfully" << endl;
cout << "priority score: " << f->priority_score << endl;
return true;
}
return false;
}
bool FMS::remove_from_heap(int id)
{
if (!heap.remove_flight(id))
return false;
count--;
return true;
}
void FMS::view_next_flight()
{
if (count == 0)
{
cout << "no flights present in the queue" << endl;
return;
}
Flight* f = heap.maximum();
f->Printflights();
cout << "priority score: " << f->priority_score << endl;
}
void FMS::clear_flight()
{
if (count == 0)
{
cout << "no flights in the queue to clear" << endl;
return;
}
Flight* f = heap.heap_extract_max();
count--;
f->status = "Departed";
f->updatePriorityScore();//to 0
cout << "flight cleared for takeoff:" << endl;
f->Printflights();
}
void FMS::declare_emergency(int id)
{
int i = heap.find_index(id);
if (i == -1)
{
cout << "Flight ID " << id << " not found" << endl;
return;
}
Flight* f = heap.value(i);
if (f->status == "Emergency")
{
cout << "Flight " << id << " is already an emergency" << endl;
return;
}
f->status = "Emergency";
int new_score = calculate_priority(*f);
heap.heap_increase_key(i, new_score);
cout << "Emergency declared for flight " << id << endl;
cout << "New priority score: " << new_score << endl;
}
void FMS::report_delay(int id, int minutes)
{
int i = heap.find_index(id);
if (i == -1)
{
cout << "Flight ID " << id << " not found" << endl;
return;
}
Flight* f = heap.value(i);
if (minutes < 1)
{
cout << "Delay must be at least 1 minute" << endl;
return;
}
if (f->delay_minutes + minutes > 99)
{
cout << "Total delay cannot go above 99 minutes" << endl;
return;
}
f->delay_minutes = f->delay_minutes + minutes;
if (f->status == "Scheduled")
f->status = "Delayed";
int total_delay = f->delay_minutes;
int new_score = calculate_priority(*f);
heap.heap_increase_key(i, new_score);
cout << "Delay reported for flight " << id << endl;
cout << "Total Delay: " << total_delay << " minutes" << endl;
cout << "New Priority Score: " << new_score << endl;
}
void FMS::display_board()
{
if (count == 0)
{
cout << "No flights in the queue" << endl;
return;
}
max_heap temp = heap;//copy of heap
cout << "\n DEPARTURE BOARD \n";
cout << "Pos | ID | Dest | Airline | Status | Score" << endl;
for (int i = 0; i < count; i++)
{
Flight* f = temp.heap_extract_max();
cout << i + 1 << " | " << f->flight_id
<< " | " << f->destination
<< " | " << f->airline
<< " | " << f->status
<< " | " << f->priority_score << endl;
}
}
#pragma once
