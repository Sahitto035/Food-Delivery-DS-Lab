// rider.h
// areas (graph), order queue, rider login and rider menu
#include "admin.h"

// ---------------- GRAPH: areas and roads ----------------
int areaCount = 0; // number of places, place 0 is the shop
string areaNames[10];
int roadMap[10][10]; // distance in km, 0 means no direct road

// read data/area.txt: count, names, then the distance table
void loadAreas()
{
    ifstream file("data/area.txt");
    if (!file)
    {
        cout << "Cannot find data/area.txt. Run the program from the project root." << endl;
        exit(0);
    }
    if (file.peek() == 0xEF) // some editors put 3 hidden bytes at the start, skip them
        file.ignore(3);
    if (!(file >> areaCount) || areaCount > 10)
    {
        cout << "data/area.txt is found, but its first line must be the number of places (like 6)." << endl;
        exit(0);
    }
    for (int i = 0; i < areaCount; i++)
        file >> areaNames[i];
    for (int i = 0; i < areaCount; i++)
        for (int j = 0; j < areaCount; j++)
            file >> roadMap[i][j];
    file.close();
}

// shortest way from the shop (0) to the target area
// we check every road again and again, until no distance can be made smaller
void shortestRoute(int target)
{
    int dist[10], parent[10];
    for (int i = 0; i < areaCount; i++)
    {
        dist[i] = 9999;
        parent[i] = -1;
    }
    dist[0] = 0;
    for (int round = 0; round < areaCount; round++)
        for (int u = 0; u < areaCount; u++)
            for (int v = 0; v < areaCount; v++)
                if (roadMap[u][v] > 0 && dist[u] + roadMap[u][v] < dist[v])
                {
                    dist[v] = dist[u] + roadMap[u][v];
                    parent[v] = u;
                }
    if (dist[target] == 9999)
    {
        cout << "No road to this area." << endl;
        return;
    }
    int path[10], length = 0; // the route is found from the back, so we print it reversed
    for (int cur = target; cur != -1; cur = parent[cur])
        path[length++] = cur;
    cout << "Shortest distance: " << dist[target] << " km" << endl << "Route: ";
    for (int i = length - 1; i >= 0; i--)
        cout << areaNames[path[i]] << (i > 0 ? " -> " : "\n");
}

// ---------------- QUEUE: orders waiting for a rider ----------------
class OrderQueue
{
public:
    int items[200]; // place of the order in the orders array
    int front, rear;
    OrderQueue()
    {
        front = 0;
        rear = -1;
    }
    bool isEmpty()
    {
        return front > rear;
    }
    void enqueue(int x)
    {
        rear++;
        items[rear] = x;
    }
    int dequeue()
    {
        front++;
        return items[front - 1]; // the order that was in the front
    }
};

// give waiting orders to free riders, first order goes to the first free rider
void assignOrders()
{
    loadRiders();
    loadOrders();
    OrderQueue waiting;
    for (int i = 0; i < orderCount; i++) // waiting orders go in the queue
        if (orders[i].riderId == 0)
            waiting.enqueue(i);
    while (!waiting.isEmpty())
    {
        RiderNode* rider = riderHead; // find the first free rider in the list
        while (rider != NULL && !riderIsFree(rider->id))
            rider = rider->next;
        if (rider == NULL) // all riders are busy, orders keep waiting
            break;
        orders[waiting.dequeue()].riderId = rider->id;
    }
    saveOrders();
}

// ---------------- rider login and menu ----------------
// gives the rider id if login is right, otherwise -1
int riderLogin()
{
    loadRiders();
    string pass;
    cout << "Rider id: ";
    int id = readNumber();
    cout << "Password: ";
    cin >> pass;
    for (RiderNode* t = riderHead; t != NULL; t = t->next)
        if (t->id == id && t->pass == pass)
        {
            cout << "Welcome " << t->name << "!" << endl;
            return id;
        }
    cout << "Wrong id or password." << endl;
    return -1;
}

// show order number i with the shortest route
void showMyOrder(int i)
{
    cout << "Order " << orders[i].id << " | Customer: " << orders[i].customer
         << " | Area: " << areaNames[orders[i].area] << endl;
    shortestRoute(orders[i].area);
}

// delete order number i and move the rider to the end of the list
void markDelivered(int i, int riderId)
{
    cout << "Order " << orders[i].id << " marked as delivered." << endl;
    for (int j = i; j < orderCount - 1; j++) // delete the order
        orders[j] = orders[j + 1];
    orderCount--;
    saveOrders();
    loadRiders();
    moveRiderToEnd(riderId);
    saveRiders();
    assignOrders(); // waiting orders go to free riders
}

void riderMenu(int riderId)
{
    int choice;
    while (true)
    {
        cout << "\n===== RIDER =====\n1. Orders\n2. Mark delivered\n3. Logout\nChoose: ";
        choice = readNumber();
        if (choice == 3)
            return;
        if (choice != 1 && choice != 2)
        {
            cout << "Wrong choice." << endl;
            continue;
        }
        int i = findMyOrder(riderId); // the order of this rider
        if (i == -1)
            cout << "No assigned orders." << endl;
        else if (choice == 1)
            showMyOrder(i);
        else
            markDelivered(i, riderId);
    }
}
