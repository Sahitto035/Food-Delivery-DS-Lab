// customer.h
// cart (stack), bill, payment, confirm order and customer menu
#include "rider.h"

// ---------------- STACK: cart ----------------
class CartItem
{
public:
    int price, qty;
    string name;
};

// stack made with an array, the last item added is on the top
class CartStack
{
public:
    CartItem items[50];
    int top;
    CartStack()
    {
        top = -1;
    }
    bool isEmpty()
    {
        return top == -1;
    }
    void push(CartItem item)
    {
        top++;
        items[top] = item;
    }
    CartItem pop()
    {
        CartItem item = items[top];
        top--;
        return item;
    }
};

// ---------------- cart work ----------------
// View Food: show the list, then put the chosen food in the cart
void viewFood(CartStack& cart)
{
    showFood();
    cout << "Enter food id (0 to go back): ";
    int id = readNumber();
    if (id == 0)
        return;
    int index = searchTree(root, id); // find the food with the tree
    if (index == -1)
    {
        cout << "Food not found." << endl;
        return;
    }
    cout << "Enter quantity: ";
    int qty = readNumber();
    if (qty <= 0 || cart.top == 49)
    {
        cout << "Wrong quantity or the cart is full." << endl;
        return;
    }
    CartItem item;
    item.name = foods[index].name;
    item.price = foods[index].price;
    item.qty = qty;
    cart.push(item);
    cout << qty << " x " << item.name << " added to cart." << endl;
}

void removeLastItem(CartStack& cart)
{
    if (cart.isEmpty())
        cout << "Cart is empty." << endl;
    else
        cout << cart.pop().name << " removed from cart." << endl;
}

// empty the cart by popping everything
void emptyCart(CartStack& cart)
{
    while (!cart.isEmpty())
        cart.pop();
}

// prints the cart and the bill, gives back the total
int showBill(CartStack& cart)
{
    int total = 0;
    cout << "\n------------- CART & BILL -------------" << endl;
    for (int i = 0; i <= cart.top; i++)
    {
        CartItem c = cart.items[i];
        cout << c.name << "  " << c.price << " x " << c.qty << " = " << c.price * c.qty << " Tk" << endl;
        total += c.price * c.qty;
    }
    cout << "---------------------------------------\nTotal : " << total << " Tk" << endl;
    return total;
}

// ---------------- View Cart and pay ----------------
void checkout(CartStack& cart, string username)
{
    if (cart.isEmpty())
    {
        cout << "Your cart is empty." << endl;
        return;
    }
    int total = showBill(cart);
    cout << "\nSelect delivery area:" << endl;
    for (int i = 1; i < areaCount; i++)
        cout << i << ". " << areaNames[i] << endl;
    cout << "Choose: ";
    int area = readNumber();
    cout << "\nPayment option:\n1. Cash on Delivery\n2. Online Payment\nChoose: ";
    int pay = readNumber();
    if (area < 1 || area >= areaCount || (pay != 1 && pay != 2))
    {
        cout << "Wrong area or payment option." << endl;
        return;
    }
    string payText = "COD";
    if (pay == 1)
        cout << "\nCash on Delivery selected. Pay " << total << " Tk to the rider." << endl;
    else
    {
        payText = "Online";
        cout << "\nOnline Payment selected. Pay " << total << " Tk by mobile banking or card." << endl;
    }
    cout << "1. Confirm order\n2. Cancel order\nChoose: ";
    int confirm = readNumber();
    if (confirm == 1)
    {
        loadOrders();
        int orderId = 1;
        if (orderCount > 0)
            orderId = orders[orderCount - 1].id + 1; // next order number
        ofstream file("orders.txt", ios::app);       // the last 0 means no rider yet
        file << orderId << " " << username << " " << area << " " << total << " " << payText << " " << 0 << endl;
        file.close();
        assignOrders(); // the order goes to the first free rider
        cout << "\nOrder confirmed! Order id: " << orderId << endl;
        cout << "Your order will be delivered soon." << endl;
    }
    else if (confirm == 2)
        cout << "Order cancelled." << endl;
    else
    {
        cout << "Wrong choice." << endl;
        return;
    }
    emptyCart(cart);
}

// ---------------- customer menu ----------------
void customerMenu(string username)
{
    CartStack cart;
    int choice;
    while (true)
    {
        cout << "\n===== WELCOME " << username << " =====\n1. View Food\n2. Remove last item from cart\n"
             << "3. Clear cart\n4. View Cart and pay\n5. Logout\nChoose: ";
        choice = readNumber();
        if (choice == 1)
            viewFood(cart);
        else if (choice == 2)
            removeLastItem(cart);
        else if (choice == 3)
        {
            emptyCart(cart);
            cout << "Cart cleared." << endl;
        }
        else if (choice == 4)
            checkout(cart, username);
        else if (choice == 5)
            return;
        else
            cout << "Wrong choice." << endl;
    }
}
