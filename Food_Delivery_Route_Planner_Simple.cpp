#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int size = 50;
const int INF = 999999;

class Location
{
protected:
    int id;
    string name;

public:
    Location() {
        id = 0;
        name = "";
    }

    Location(int i, string n) {
        id = i;
        name = n;
    }

    virtual void display() = 0;

    string getName() {
        return name;
    }

    int getId() {
        return id;
    }

    virtual ~Location() {
    }
};

class Restaurant : public Location 
{
private:
    string cuisine;
public:
    Restaurant(int i, string n, string c) : Location(i, n) 
	{
        cuisine = c;
    }
    void display() {
        cout << "[Restaurant] ID: " << id << " | Name: " << name
             << " | Cuisine: " << cuisine << endl;
    }
};

class Customer : public Location 
{
private:
    string address;
public:
    Customer(int i, string n, string a) : Location(i, n) {
        address = a;
    }
    void display() {
        cout << "[Customer] ID: " << id << " | Name: " << name
             << " | Address: " << address << endl;
    }
};

class Graph 
{
private:
    double roads[size][size];
    int totalLocations;
    friend class RouteManager;
public:
    Graph() 
	{
        totalLocations = 0;
        for (int i = 0; i < size; i++) 
		{
            for (int j = 0; j < size; j++) 
			{
                roads[i][j] = 0;
            }
        }
    }

    void addLocation() 
	{
        if (totalLocations < size)
            totalLocations++;
    }

    bool addRoad(int u, int v, double distance) 
	{
        if (u < 0 || v < 0 || u >= totalLocations || v >= totalLocations)
            return false;
        if (u == v || distance <= 0 || roads[u][v] != 0)
            return false;

        roads[u][v] = distance;
        roads[v][u] = distance; 
        return true;
    }
};

class DeliveryHistory 
{
private:
    struct Node 
	{
        string data;
        Node* next;
    };
    Node* head;
public:
    DeliveryHistory() { head = NULL; }

    void add(string details) {
        Node* newNode = new Node;
        newNode->data = details;
        newNode->next = head;
        head = newNode;
    }

    void display() 
	{
        if (head == NULL) {
            cout << "No delivery history available.\n";
            return;
        }
        cout << "\n------ DELIVERY HISTORY ------\n";
        Node* temp = head;
        int count = 1;
        while (temp != NULL) 
		{
            cout << count << ". " << temp->data << endl;
            temp = temp->next;
            count++;
        }
    }

    ~DeliveryHistory() 
	{
        while (head != NULL) 
		{
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

class DeliveryReceipt 
{
private:
    string restaurantName;
    string customerNames[size];
    string routeNames[size * size];
    int customerCount;
    int routeCount;
    double distance;
    double time;
    friend void printReceipt(DeliveryReceipt r);
    friend class RouteManager;
public:
    DeliveryReceipt() 
	{
        customerCount = 0;
        routeCount = 0;
        distance = 0;
        time = 0;
    }
    void setRestaurant(string n) { restaurantName = n; }
    void addCustomer(string n) {
        if (customerCount < size)
            customerNames[customerCount++] = n;
    }
    void addRouteLocation(string n) {
        if (routeCount < size * size)
            routeNames[routeCount++] = n;
    }
    void addDistance(double d) { distance += d; }
    void setTime(double t) { time = t; }
};

void printReceipt(DeliveryReceipt r) 
{
    cout << "\n========== DELIVERY RECEIPT ==========\n";
    cout << "Restaurant: " << r.restaurantName << endl;
    cout << "Delivery sequence: ";
    for (int i = 0; i < r.customerCount; i++) 
	{
        cout << r.customerNames[i];
        if (i < r.customerCount - 1) cout << " -> ";
    }
    cout << "\nComplete route: ";
    for (int i = 0; i < r.routeCount; i++) 
	{
        cout << r.routeNames[i];
        if (i < r.routeCount - 1) cout << " -> ";
    }
    cout << fixed << setprecision(2);
    cout << "\nTotal distance: " << r.distance << " km";
    cout << "\nEstimated time: " << r.time << " minutes" << endl;
    cout << "======================================\n";
}

class RouteManager 
{
private:
    Graph graph;
    Location* locations[size];
    string locationType[size];
    int restaurantCount;
    int customerCount;
    DeliveryHistory history;
    double riderSpeed;

    double dijkstra(int source, int destination, int parent[]) 
	{
        double distance[size];
        bool visited[size];

        for (int i = 0; i < graph.totalLocations; i++) {
            distance[i] = INF;
            visited[i] = false;
            parent[i] = -1;
        }
        distance[source] = 0;

        for (int count = 0; count < graph.totalLocations; count++) {
            int current = -1;
            double minimum = INF;

            for (int i = 0; i < graph.totalLocations; i++) {
                if (!visited[i] && distance[i] < minimum) {
                    minimum = distance[i];
                    current = i;
                }
            }

            if (current == -1) break;
            visited[current] = true;

            for (int j = 0; j < graph.totalLocations; j++) {
                if (graph.roads[current][j] > 0 && !visited[j]) {
                    double newDistance = distance[current] + graph.roads[current][j];
                    if (newDistance < distance[j]) {
                        distance[j] = newDistance;
                        parent[j] = current;
                    }
                }
            }
        }
        return distance[destination];
    }

    bool isRestaurant(int id) {
        return id >= 0 && id < graph.totalLocations && locationType[id] == "Restaurant";
    }

    bool isCustomer(int id) {
        return id >= 0 && id < graph.totalLocations && locationType[id] == "Customer";
    }

    void showLocations() {
        if (graph.totalLocations == 0) {
            cout << "No locations added yet.\n";
            return;
        }
        cout << "\n------ ALL LOCATIONS ------\n";
        for (int i = 0; i < graph.totalLocations; i++)
            locations[i]->display();
    }

public:
    RouteManager() {
        restaurantCount = 0;
        customerCount = 0;
        riderSpeed = 30;
        for (int i = 0; i < size; i++) {
            locations[i] = NULL;
            locationType[i] = "";
        }
    }

    ~RouteManager() {
        for (int i = 0; i < graph.totalLocations; i++)
            delete locations[i];
    }

    void addRestaurant() {
        if (graph.totalLocations >= size) {
            cout << "Maximum locations reached.\n";
            return;
        }
        string name, cuisine;
        cout << "Enter restaurant name: ";
        getline(cin >> ws, name);
        cout << "Enter cuisine type: ";
        getline(cin, cuisine);

        int id = graph.totalLocations;
        locations[id] = new Restaurant(id, name, cuisine);
        locationType[id] = "Restaurant";
        graph.addLocation();
        restaurantCount++;
        cout << "Restaurant added. ID = " << id << endl;
    }

    void addCustomer() {
        if (graph.totalLocations >= size) {
            cout << "Maximum locations reached.\n";
            return;
        }
        string name, address;
        cout << "Enter customer name: ";
        getline(cin >> ws, name);
        cout << "Enter customer address: ";
        getline(cin, address);

        int id = graph.totalLocations;
        locations[id] = new Customer(id, name, address);
        locationType[id] = "Customer";
        graph.addLocation();
        customerCount++;
        cout << "Customer added. ID = " << id << endl;
    }

    void addRoad() {
        if (graph.totalLocations < 2) {
            cout << "Add at least two locations first.\n";
            return;
        }
        showLocations();
        int u, v;
        double d;
        cout << "Enter first location ID: ";
        cin >> u;
        cout << "Enter second location ID: ";
        cin >> v;
        cout << "Enter distance in km: ";
        cin >> d;

        if (cin.fail()) {
            cout << "Invalid input.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }
        if (graph.addRoad(u, v, d))
            cout << "Road added successfully.\n";
        else
            cout << "Invalid road or road already exists.\n";
    }

    void displayLocations() { showLocations(); }

    void displayRoads() {
        bool found = false;
        cout << "\n------ ROAD NETWORK ------\n";
        for (int i = 0; i < graph.totalLocations; i++) {
            for (int j = i + 1; j < graph.totalLocations; j++) {
                if (graph.roads[i][j] > 0) {
                    cout << locations[i]->getName() << " <-> "
                         << locations[j]->getName() << " : "
                         << graph.roads[i][j] << " km\n";
                    found = true;
                }
            }
        }
        if (!found) cout << "No roads added yet.\n";
    }

    void findOneRoute() {
        if (restaurantCount == 0 || customerCount == 0) {
            cout << "Add a restaurant and a customer first.\n";
            return;
        }
        showLocations();
        int source, destination;
        cout << "Enter restaurant ID: ";
        cin >> source;
        cout << "Enter customer ID: ";
        cin >> destination;
        if (cin.fail()) {
            cout << "Invalid input.\n";
            cin.clear(); cin.ignore(1000, '\n');
            return;
        }
        if (!isRestaurant(source) || !isCustomer(destination)) {
            cout << "Please enter a valid restaurant ID and customer ID.\n";
            return;
        }

        int parent[size];
        double totalDistance = dijkstra(source, destination, parent);
        if (totalDistance == INF) {
            cout << "No route exists between these locations.\n";
            return;
        }

        int path[size], pathCount = 0;
        int current = destination;
        while (current != -1) {
            path[pathCount++] = current;
            current = parent[current];
        }
        cout << "\nShortest route: ";
        for (int i = pathCount - 1; i >= 0; i--) {
            cout << locations[path[i]]->getName();
            if (i > 0) cout << " -> ";
        }
        double minutes = (totalDistance / riderSpeed) * 60;
        cout << fixed << setprecision(2);
        cout << "\nTotal distance: " << totalDistance << " km";
        cout << "\nEstimated time: " << minutes << " minutes\n";
    }

    void multiDelivery() {
        if (restaurantCount == 0 || customerCount == 0) {
            cout << "Add a restaurant and customers first.\n";
            return;
        }
        showLocations();
        int restaurant;
        cout << "Enter starting restaurant ID: ";
        cin >> restaurant;
        if (cin.fail()) {
            cout << "Invalid input.\n";
            cin.clear(); cin.ignore(1000, '\n');
            return;
        }
        if (!isRestaurant(restaurant)) {
            cout << "Invalid restaurant ID.\n";
            return;
        }

        int count;
        cout << "How many customers to deliver? ";
        cin >> count;
        if (cin.fail() || count < 1 || count > customerCount || count > size) {
            cout << "Invalid number of customers.\n";
            cin.clear(); cin.ignore(1000, '\n');
            return;
        }

        int selected[size];
        bool delivered[size] = {false};
        for (int i = 0; i < count; i++) {
            cout << "Enter customer ID " << i + 1 << ": ";
            cin >> selected[i];
            if (cin.fail()) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                return;
            }
            if (!isCustomer(selected[i])) {
                cout << "Invalid customer ID. Start multi-delivery again.\n";
                return;
            }
            for (int j = 0; j < i; j++) {
                if (selected[i] == selected[j]) {
                    cout << "Duplicate customer ID. Start again.\n";
                    return;
                }
            }
        }

        DeliveryReceipt receipt;
        receipt.setRestaurant(locations[restaurant]->getName());
        receipt.addRouteLocation(locations[restaurant]->getName());
        int current = restaurant;

        for (int step = 0; step < count; step++) {
            int nearest = -1;
            double shortest = INF;
            int chosenParent[size];

            for (int i = 0; i < count; i++) {
                if (!delivered[i]) {
                    int parent[size];
                    double d = dijkstra(current, selected[i], parent);
                    if (d < shortest) {
                        shortest = d;
                        nearest = i;
                        for (int j = 0; j < graph.totalLocations; j++)
                            chosenParent[j] = parent[j];
                    }
                }
            }

            if (nearest == -1 || shortest == INF) {
                cout << "Some selected customers cannot be reached.\n";
                return;
            }
            
            int path[size], pathCount = 0;
            int node = selected[nearest];
            while (node != -1) {
                path[pathCount++] = node;
                node = chosenParent[node];
            }
            for (int k = pathCount - 2; k >= 0; k--)
                receipt.addRouteLocation(locations[path[k]]->getName());

            receipt.addCustomer(locations[selected[nearest]]->getName());
            receipt.addDistance(shortest);
            current = selected[nearest];
            delivered[nearest] = true;
        }

        double minutes = (receipt.distance / riderSpeed) * 60;
        receipt.setTime(minutes);
        printReceipt(receipt);

        string record = receipt.restaurantName + " - ";
        for (int i = 0; i < count; i++) {
            record += receipt.customerNames[i];
            if (i < count - 1) record += ", ";
        }
        record += " | Distance: " + to_string(receipt.distance) + " km";
        history.add(record);
    }

    void changeSpeed() 
	{
        double speed;
        cout << "Enter rider speed in km/h: ";
        cin >> speed;
        if (cin.fail() || speed <= 0) {
            cout << "Invalid speed.\n";
            cin.clear(); cin.ignore(1000, '\n');
            return;
        }
        riderSpeed = speed;
        cout << "Rider speed updated.\n";
    }

    void showHistory() { history.display(); }

    void run() 
	{
        int choice;
        do {
            cout << "\n====================================\n";
            cout << "     FOOD DELIVERY ROUTE PLANNER\n";
            cout << "====================================\n";
            cout << "1. Add Restaurant\n";
            cout << "2. Add Customer\n";
            cout << "3. Add Road\n";
            cout << "4. Display Locations\n";
            cout << "5. Display Road Network\n";
            cout << "6. Find Shortest Route\n";
            cout << "7. Multi-Customer Delivery\n";
            cout << "8. Change Rider Speed\n";
            cout << "9. Delivery History\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            if (cin.fail()) {
                cout << "Invalid menu input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                choice = -1;
                continue;
            }

            switch (choice) {
                case 1: addRestaurant(); break;
                case 2: addCustomer(); break;
                case 3: addRoad(); break;
                case 4: displayLocations(); break;
                case 5: displayRoads(); break;
                case 6: findOneRoute(); break;
                case 7: multiDelivery(); break;
                case 8: changeSpeed(); break;
                case 9: showHistory(); break;
                case 0: cout << "Thank you for using the system.\n"; break;
                default: cout << "Please select a valid menu option.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    RouteManager app;
    app.run();
    return 0;
}
