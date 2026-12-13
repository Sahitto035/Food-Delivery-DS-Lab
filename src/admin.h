// admin.h
// rider linked list, order file and admin menu
#include "product.h"

// ---------------- LINKED LIST: riders ----------------
class RiderNode
{
public:
    int id;
    string name, pass;
    RiderNode* next;
    RiderNode(int i, string n, string p)
    {
        id = i;
        name = n;
        pass = p;
        next = NULL;
    }
};
RiderNode* riderHead = NULL;

// add a rider at the end of the list
void addToList(int id, string name, string pass)
{
    RiderNode* n = new RiderNode(id, name, pass);
    if (riderHead == NULL)
    {
        riderHead = n;
        return;
    }
    RiderNode* temp = riderHead;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = n;
}
 
// read riders.txt and make the list
void loadRiders()
{
    riderHead = NULL; // start a new list
    ifstream file("data/riders.txt");  // read rider data
    int id;
    string name, pass;
    while (file >> id >> name >> pass)
        addToList(id, name, pass);
    file.close();
}

void saveRiders()
{
    ofstream file("data/riders.txt");
    for (RiderNode* t = riderHead; t != NULL; t = t->next)
        file << t->id << " " << t->name << " " << t->pass << endl;
//write rider data from linked list to rider.txt

    file.close();
}

// move a rider to the end of the list: make the list again, this rider goes last
void moveRiderToEnd(int id)
{
    RiderNode* old = riderHead;
    RiderNode* moved = NULL;
    riderHead = NULL;
    for (RiderNode* t = old; t != NULL; t = t->next)
        if (t->id == id)
            moved = t;
        else
            addToList(t->id, t->name, t->pass);
    if (moved != NULL)
        addToList(moved->id, moved->name, moved->pass);
}

void addRider()
{
    int id;
    string name, pass;
    cout << "Enter rider id: ";
    id = readNumber();
    for (RiderNode* t = riderHead; t != NULL; t = t->next)
        if (t->id == id)
            id = 0; // this id is already used
    if (id <= 0)
    {
        cout << "Wrong id or id already used." << endl;
        return;
    }
    cout << "Enter rider name: ";
    cin >> name;
    cout << "Enter rider password: ";
    cin >> pass;
    addToList(id, name, pass);
    saveRiders();
    cout << "Rider added." << endl;
}

// ---------------- orders from file (array) ----------------
class Order
{
public:
    int id, area, total, riderId; // riderId 0 means no rider yet
    string customer, payment;
};
Order orders[200];
int orderCount = 0;

void loadOrders()
{
    orderCount = 0;
    ifstream file("data/orders.txt");
    Order o;
    while (orderCount < 200 && file >> o.id >> o.customer >> o.area >> o.total >> o.payment >> o.riderId)
        orders[orderCount++] = o;
    file.close();
}

void saveOrders()
{
    ofstream file("data/orders.txt");
    for (int i = 0; i < orderCount; i++)
        file << orders[i].id << " " << orders[i].customer << " " << orders[i].area << " " << orders[i].total << " "
             << orders[i].payment << " " << orders[i].riderId << endl;
    file.close();
}

// a rider is free if no order is given to him
bool riderIsFree(int riderId)
{
    for (int i = 0; i < orderCount; i++)
        if (orders[i].riderId == riderId)
            return false;
    return true;
}

// gives the place of this rider's order in the orders array, or -1
int findMyOrder(int riderId)
{
    loadOrders();
    for (int i = 0; i < orderCount; i++)
        if (orders[i].riderId == riderId)
            return i;
    return -1;
}

// ---------------- admin menu ----------------
void adminMenu()
{
    loadRiders();
    int choice;
    while (true)
    {
        cout << "\n===== ADMINISTRATION =====\n1. Add rider\n2. View products\n3. Add product\n"
             << "4. Delete product\n5. Update price\n6. Back\nChoose: ";
        choice = readNumber();
        if (choice == 1)
            addRider();
        else if (choice == 2)
            showFood();
        else if (choice == 3)
            addFood();
        else if (choice == 4)
            deleteFood();
        else if (choice == 5)
            updatePrice();
        else if (choice == 6)
            return;
        else
            cout << "Wrong choice." << endl;
    }
}
