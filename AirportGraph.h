#ifndef AIRPORTGRAPH_H
#define AIRPORTGRAPH_H
#include <iostream>
#include <string>
#include <climits>
#include <fstream>
#include <sstream>
#include "FlightBST.h"
using namespace std;
struct Route
{
int destination;//index of airport connected to cur airport
int weight;//distance
Route* next;//ll next ptr
};
struct Airport
{
string name;
Route* listData;
Airport()
{
name = "";
listData = nullptr;
}
};
const int MAX_AIRPORTS = 20;
class Graph
{
private:
Airport airports[MAX_AIRPORTS];
int count;
void findAllRoutesDFS(int u,int d,bool visited[],int path[],int pathLength,
int currentDistance,int& shortestDistance,int shortestPath[],int& shortestLength,
bool& found);
public:
Graph()
{
count = 0;
}
void loadRoutes()
{
ifstream file("routes.txt");
if (!file.is_open())
{
cout << "Unable to open routes.txt\n";
return;
}
string sources[200], destinations[200];
int distances[200];
int routeCount = 0;
string line;
getline(file, line);
while (getline(file, line) && routeCount < 200)
{
if (line.empty()) continue;
stringstream ss(line);
string distanceText;
getline(ss, sources[routeCount], ',');
getline(ss, destinations[routeCount], ',');
getline(ss, distanceText, ',');
if (sources[routeCount].empty() || destinations[routeCount].empty() || distanceText.empty())
continue;
distances[routeCount] = stoi(distanceText);
routeCount++;
}
file.close();
for (int i = routeCount - 1; i >= 0; i--) //loop runs backward i.e it processes the stored routes in reverse order
{//values are temp stored in arrays na toh this adds the airports if they don't alr exist
if (findAirport(sources[i]) == -1) addAirport(sources[i]);
//does the same for des
if (findAirport(destinations[i]) == -1) addAirport(destinations[i]);
addRoute(sources[i], destinations[i], distances[i]);//the connection is inserted into graphs
}
cout << "Airport network loaded successfully.\n";
}
void saveRoutes()
{ //saves graph to routes.txt bytraversing each airport's adjacency list
ofstream file("routes.txt");
if (!file.is_open())
{
cout << "Unable to save routes.txt\n";
return;
}
string sources[200], destinations[200];
int distances[200];
int routeCount = 0;
for (int i = 0; i < count; i++)
{
Route* temp = airports[i].listData;
while (temp != nullptr && routeCount < 200)
{
if (i < temp->destination) //bcz graph is unidrected this ensures keh only one dir is saved
{
sources[routeCount] = airports[i].name;
destinations[routeCount] = airports[temp->destination].name;
distances[routeCount] = temp->weight;
routeCount++;
}
temp = temp->next;
}
}
file << "Airport1,Airport2,Distance\n";
for (int i = routeCount - 1; i >= 0; i--)
file << sources[i] << "," << destinations[i] << ","
<< distances[i] << "\n";
file.close();
cout << "Airport network saved successfully.\n";
}
bool hasDirectRoute(string source, string destination)
{
int s = findAirport(source);
int d = findAirport(destination);
if (s == -1 || d == -1) return false;
Route* temp = airports[s].listData;
while (temp != nullptr)
{
if (temp->destination == d) return true;
temp = temp->next;
}
return false;
}
int findAirport(string name)
{
for (int i = 0; i < count; i++)
{
if (airports[i].name == name)
return i;
}
return -1;
}
void addAirport(string name)
{
if (count == MAX_AIRPORTS)
{
cout << "Airport limit reached\n";
return;
}
if (findAirport(name) != -1)
{
cout << "Airport already existss\n";
return;
}
airports[count].name = name;
airports[count].listData = nullptr;
count++;
cout << "Airport added successfully\n";
}
void addRoute(string source, string destination, int weight)
{
int s = findAirport(source);
int d = findAirport(destination);
if (s == -1 || d == -1)
{
cout << "Airport not found\n";
return;
}
if (s == d)
{
cout << "Self-routes are not allowed\n";
return;
}
if (weight <= 0)
{
cout << "Distance must be positive\n";
return;
}
Route* temp = airports[s].listData;
while (temp != nullptr)
{
if (temp->destination == d)
{
cout << "Route already exists\n";
return;
}
temp = temp->next;
}
Route* newRoute = new Route; //route created dynamically
newRoute->destination = d;
newRoute->weight = weight;
newRoute->next = airports[s].listData;
airports[s].listData = newRoute;
//inserts at the beginning of source airport
Route* reverseRoute = new Route;
reverseRoute->destination = s;
reverseRoute->weight = weight;
reverseRoute->next = airports[d].listData;
airports[d].listData = reverseRoute;
//v imp bcz our graph is undirected
cout << "Route added successfully.\n";
}
void displayNetwork()
{
cout << "\nAirport Network:\n";
for (int i = 0; i < count; i++)//outer loop visits each airport
{
cout << airports[i].name << " -> ";
Route* temp = airports[i].listData;
while (temp != nullptr)
{ //inner loop traverses its ll of routes
cout << airports[temp->destination].name
<< " (" << temp->weight << " km) -> ";
temp = temp->next;
}
cout << "NULL\n";
}
}
void BFS(string start)
{
int s = findAirport(start); // find the starting pt
if (s == -1)
{
cout << "Starting airport not found.\n";
return;
}
const int WHITE = 0;
const int GRAY = 1;
const int BLACK = 2;
int color[MAX_AIRPORTS];
for (int i = 0; i < count; i++)
{//initially toh sare airports unvisited hein
color[i] = WHITE;
}
int queue[MAX_AIRPORTS];
int front = 0;
int rear = 0;
color[s] = GRAY; //staring airport ko grey mark krdia
queue[rear++] = s;//then queue mein daal dia
cout << "\nReachable Airports from "
<< airports[s].name << ":\n";
while (front < rear)
{
int u = queue[front++]; //next airport is removed from queue
cout << airports[u].name << endl;
Route* temp = airports[u].listData; //ptr poitning to first airport
while (temp != nullptr)
{
int v = temp->destination;
if (color[v] == WHITE)
{//if neighbour not visited, marked grey to add it to the queue
color[v] = GRAY;
queue[rear++] = v;
}
temp = temp->next;
}
color[u] = BLACK; //after sari processing
}
cout << "Total Reachable Airports: "
<< rear << endl;
}
void fewestStopsRoute(string source, string destination, fms* records = nullptr)
{//finds a route btw 2 airport that uses fewest no of connections
// that is it finds the fewest legs
int s = findAirport(source);
int d = findAirport(destination);
if (s == -1 || d == -1)
{
cout << "Airport not found.\n";
return;
}
const int WHITE = 0;
const int GRAY = 1;
const int BLACK = 2;
int color[MAX_AIRPORTS]; //keeps track of whether an airport has been visited
int distance[MAX_AIRPORTS];//stores no of edges from starting pt
int parent[MAX_AIRPORTS];//stores which airport we came from when discovering cur airport
for (int i = 0; i < MAX_AIRPORTS; i++) //intializationn
{
color[i] = WHITE;
distance[i] = -1;
parent[i] = -1;
}
int queue[MAX_AIRPORTS];
int front = 0;
int rear = 0;
color[s] = GRAY;
distance[s] = 0;
queue[rear++] = s; //starting airport dec gray, dis 0 krdia then add krdia in queue
while (front < rear)
{
int u = queue[front++];
Route* temp = airports[u].listData;
while (temp != nullptr)
{ //suppose lhr pr hai n we’ve discovered isl, toh it becomes grey
// dis 1, parent lhr, n isl is added to queue while lhr dequeue hoa tha before all of this
int v = temp->destination;
if (color[v] == WHITE)
{
color[v] = GRAY;
distance[v] = distance[u] + 1;
parent[v] = u;
queue[rear++] = v;
if (v == d)
break;
}
temp = temp->next;
}
color[u] = BLACK;
if (color[d] != WHITE)
break;
}
if (color[d] == WHITE)
{
cout << "No route exists between these airports\n";
return;
}
int path[MAX_AIRPORTS];
int pathLength = 0;
int current = d; //des se start krte n move back thru the parent array
while (current != -1 && current >= 0 && current < count && pathLength < MAX_AIRPORTS)
{
path[pathLength++] = current;
current = parent[current];
}
if (pathLength == 0 || path[pathLength - 1] != s)
{
cout << "Unable to reconstruct the route\n";
return;
}
cout << "\nFewest-Stops Route:\n";
int totalDistance = 0;
for (int i = pathLength - 1; i >= 0; i--)
{//to display routes from souce to des
cout << airports[path[i]].name;
if (i > 0)
{
cout << " -> ";
int from = path[i];
int to = path[i - 1];
Route* temp = airports[from].listData;
while (temp != nullptr)
{
if (temp->destination == to)
{
cout << "(" << temp->weight << " km) -> ";
//finds the edges connecting each pair of airprts in thepath n adds its weight
totalDistance += temp->weight;
if (records != nullptr)
{
cout << "\nWaiting flights " << airports[from].name
<< " -> " << airports[to].name << ":\n";
records->ShowWaitingFlights(airports[from].name, airports[to].name);
}
break;
}
temp = temp->next;
}
}
}
cout << "\nNumber of legs: " << distance[d];
cout << "\nTotal distance: " << totalDistance << " km\n";
}
void allPossibleRoutes(string source, string destination)
{
int s = findAirport(source);
int d = findAirport(destination);
if (s == -1 || d == -1)
{
cout << "Airport not found\n";
return;
}
bool visited[MAX_AIRPORTS] = { //remembers which arports are cur part of the path
false };
int path[MAX_AIRPORTS]; //stpres the cur roiute that we are exploring
int shortestPath[MAX_AIRPORTS]; //stores best route found abhi tk
int shortestDistance = INT_MAX; //stores the smallest total dis abhi tk
int shortestLength = 0; //stores no of airports in that route best one
bool found = false;
cout << "\nAll Possible Routes:\n";
findAllRoutesDFS(s,d,visited,path,0,0,shortestDistance,
shortestPath,shortestLength,found); //recurs func
if (!found)
{
cout << "No route exists between these airports.\n";
return;
}
cout << "\nShortest Distance Route:\n";
for (int i = 0; i < shortestLength; i++)
{
cout << airports[shortestPath[i]].name;
if (i < shortestLength - 1)
cout << " -> ";
}
cout << "\nShortest distance: "
<< shortestDistance << " km\n";
}
};
void Graph::findAllRoutesDFS(int u, int d, bool visited[], int path[], int pathLength, int currentDistance,
int& shortestDistance, int shortestPath[], int& shortestLength, bool& found)
{
visited[u] = true; //marking the cur airport visited to prevent the cur route form revisitng the same airport
path[pathLength] = u;
pathLength++;
if (u == d)
{//if true then we've found a complete route
found = true;
for (int i = 0; i < pathLength; i++)
{//displays the route
cout << airports[path[i]].name;
if (i < pathLength - 1)
cout << " -> ";
}
cout << " | Legs: " << pathLength - 1; //dispalys no of legs
cout << " | Distance: " << currentDistance << " km\n"; //displays total distance
if (currentDistance < shortestDistance)
{//updating the shortest path
shortestDistance = currentDistance;
shortestLength = pathLength;
for (int i = 0; i < pathLength; i++)
{ //sp array used bcz path array keeps changing as dfs explore other routes
//basically we use this array to preserve the best route found so far
shortestPath[i] = path[i];
}
}
visited[u] = false;
return;
}
Route* temp = airports[u].listData;
while (temp != nullptr)
{ //exploring connected airports
int v = temp->destination;
if (!visited[v])
{
findAllRoutesDFS(v, d, visited, path, pathLength, currentDistance + temp->weight,
shortestDistance, shortestPath, shortestLength, found);
}
temp = temp->next;
}
visited[u] = false; //bactracking mtlb undoing the cur path choice so we can explore another possible path
}
#endif
