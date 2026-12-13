// main.cpp
// Food Delivery Management System (console project)
// main menu, admin login and customer register/login, the other parts are in the header files
#include "customer.h"

// only one admin account
const string ADMIN_ID = "admin";
const string ADMIN_PASS = "1234";

void adminLogin()
{
    string id, pass;
    cout << "Admin id: ";
    cin >> id;
    cout << "Password: ";
    cin >> pass;
    if (id == ADMIN_ID && pass == ADMIN_PASS)
        adminMenu();
    else
        cout << "Wrong id or password." << endl;
}

void registerCustomer()
{
    string u, p, fileUser, filePass;
    cout << "Choose a username: ";
    cin >> u;
    ifstream in("data/customers.txt");
    while (in >> fileUser >> filePass) // check if the username is already used
    {
        if (fileUser == u)
        {
            cout << "This username is taken." << endl;
            return;
        }
    }
    in.close();
    cout << "Choose a password: ";
    cin >> p;
    ofstream file("data/customers.txt", ios::app); // app = add at the end of the file
    file << u << " " << p << endl;
    file.close();
    cout << "Registration done. Now you can login." << endl;
}

// gives the username if login is right, otherwise an empty string
string customerLogin()
{
    string u, p, fileUser, filePass;
    cout << "Username: ";
    cin >> u;
    cout << "Password: ";
    cin >> p;
    ifstream file("data/customers.txt");
    while (file >> fileUser >> filePass)
    {
        if (fileUser == u && filePass == p)
            return u;
    }
    cout << "Wrong username or password." << endl;
    return "";
}

void customerArea()
{
    int choice;
    while (true)
    {
        cout << "\n===== CUSTOMER =====\n1. Register\n2. Login\n3. Back\nChoose: ";
        choice = readNumber();
        if (choice == 1)
            registerCustomer();
        else if (choice == 2)
        {
            string user = customerLogin();
            if (user != "")
                customerMenu(user);
        }
        else if (choice == 3)
            return;
        else
            cout << "Wrong choice." << endl;
    }
}

int main()
{
    loadFoods(); // read data/products.txt, make the array and the tree
    loadAreas(); // read data/area.txt, make the road graph
    int choice;
    while (true)
    {
        cout << "\n=====================================\n   FOOD DELIVERY MANAGEMENT SYSTEM\n"
             << "=====================================\n1. Administration\n2. Customer\n3. Rider\n4. Exit\nChoose: ";
        choice = readNumber();
        if (choice == 1)
            adminLogin();
        else if (choice == 2)
            customerArea();
        else if (choice == 3)
        {
            int riderId = riderLogin();
            if (riderId != -1)
                riderMenu(riderId);
        }
        else if (choice == 4)
        {
            cout << "Thank you, goodbye!" << endl;
            return 0;
        }
        else
            cout << "Wrong choice, try again." << endl;
    }
}
