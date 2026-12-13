// product.h
// food list using an array and a tree (BST)
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

// reads a number, gives 0 if the user types letters
int readNumber()
{
    string s;
    if (!(cin >> s))
        exit(0); // input finished, close the program
    return atoi(s.c_str());
}

// ---------------- ARRAY: all foods ----------------
class Food
{
public:
    int id, price;
    string name;
};
Food foods[100];
int foodCount = 0;

// ---------------- TREE: BST to search a food by id ----------------
class TreeNode
{
public:
    int id, index; // index = place of the food in the foods array
    TreeNode *left, *right;
    TreeNode(int i, int pos)
    {
        id = i;
        index = pos;
        left = NULL;
        right = NULL;
    }
};
TreeNode* root = NULL;

// add an id in the tree
TreeNode* insertNode(TreeNode* node, int id, int index)
{
    if (node == NULL)
        return new TreeNode(id, index);
    if (id < node->id)
        node->left = insertNode(node->left, id, index);
    else
        node->right = insertNode(node->right, id, index);
    return node;
}

// find an id, gives the array index or -1 if not found
int searchTree(TreeNode* node, int id)
{
    while (node != NULL)
    {
        if (id == node->id)
            return node->index;
        if (id < node->id)
            node = node->left; // smaller id goes left
        else
            node = node->right; // bigger id goes right
    }
    return -1;
}

// inorder prints the foods sorted by id
void showInorder(TreeNode* node)
{
    if (node == NULL)
        return;
    showInorder(node->left);
    Food f = foods[node->index];
    cout << f.id << "\t" << f.name << "\t\t" << f.price << " Tk" << endl;
    showInorder(node->right);
}

// make the tree again from the array
void buildTree()
{
    root = NULL;
    for (int i = 0; i < foodCount; i++)
        root = insertNode(root, foods[i].id, i);
}

// ---------------- food file ----------------
void loadFoods()
{
    ifstream file("data/products.txt");
    if (file.peek() == 0xEF) // skip the 3 hidden bytes that some editors put at the start
        file.ignore(3);
    foodCount = 0;
    while (foodCount < 100 && file >> foods[foodCount].id >> foods[foodCount].name >> foods[foodCount].price)
        foodCount++;
    file.close();
    buildTree();
}

void saveFoods()
{
    ofstream file("data/products.txt");
    for (int i = 0; i < foodCount; i++)
        file << foods[i].id << " " << foods[i].name << " " << foods[i].price << endl;
    file.close();
}

// ---------------- food work ----------------
void showFood()
{
    cout << "\nID\tName\t\tPrice\n-------------------------------" << endl;
    showInorder(root);
}

// show the food list, ask an id, gives the array index or -1
int chooseFood()
{
    showFood();
    cout << "Enter food id: ";
    int index = searchTree(root, readNumber());
    if (index == -1)
        cout << "Food not found." << endl;
    return index;
}

void addFood()
{
    Food f;
    cout << "Enter food id: ";
    f.id = readNumber();
    if (f.id <= 0 || foodCount == 100 || searchTree(root, f.id) != -1)
    {
        cout << "Wrong id or id already used." << endl;
        return;
    }
    cout << "Enter food name (use _ instead of space): ";
    cin >> f.name;
    cout << "Enter price: ";
    f.price = readNumber();
    foods[foodCount] = f;
    root = insertNode(root, f.id, foodCount);
    foodCount++;
    saveFoods();
    cout << "Food added." << endl;
}

void deleteFood()
{
    int index = chooseFood();
    if (index == -1)
        return;
    for (int i = index; i < foodCount - 1; i++) // shift the array to cover the deleted food
        foods[i] = foods[i + 1];
    foodCount--;
    saveFoods();
    buildTree(); // places changed, so make the tree again
    cout << "Food deleted." << endl;
}

void updatePrice()
{
    int index = chooseFood();
    if (index == -1)
        return;
    cout << "Old price of " << foods[index].name << " is " << foods[index].price << endl;
    cout << "Enter new price: ";
    foods[index].price = readNumber();
    saveFoods();
    cout << "Price updated." << endl;
}
