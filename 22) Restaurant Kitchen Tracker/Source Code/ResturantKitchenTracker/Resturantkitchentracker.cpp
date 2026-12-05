#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
struct Ticket {
    int ticketID;
    int itemID;
    string itemName;
    int quantity;
    double totalPrice;
    bool completed;
};

struct MenuNode {
    int itemID;
    string name;
    double price;
    MenuNode* next;
};

struct QueueNode {
    Ticket data;
    QueueNode* next;
};

struct StackNode {
    Ticket data;
    StackNode* next;
};

struct BSTNode {
    Ticket data;
    BSTNode* left;
    BSTNode* right;
};

MenuNode* menuHead = NULL;
QueueNode* front = NULL;
QueueNode* rear = NULL;
StackNode* top = NULL;
BSTNode* ticketRoot = NULL;
bool inputClosed = false;

int readInt(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }

        if (cin.eof()) {
            inputClosed = true;
            return 0;
        }

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter a whole number.\n";
    }
}

double readDouble(string message) {
    double value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }

        if (cin.eof()) {
            inputClosed = true;
            return 0.0;
        }

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter a number.\n";
    }
}

string readLine(string message) {
    string value;

    while (true) {
        cout << message;

        if (!getline(cin, value)) {
            inputClosed = true;
            return "";
        }

        if (value.find_first_not_of(" \t") != string::npos) {
            return value;
        }

        cout << "This field cannot be empty.\n";
    }
}

int menuSize() {
    int count = 0;
    MenuNode* temp = menuHead;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    return count;
}

MenuNode* searchMenuItem(int itemID) {
    MenuNode* temp = menuHead;

    while (temp != NULL) {
        if (temp->itemID == itemID) {
            return temp;
        }
        temp = temp->next;
    }

    return NULL;
}

bool itemUsedInTickets(BSTNode* root, int itemID) {
    if (root == NULL) {
        return false;
    }

    if (root->data.itemID == itemID) {
        return true;
    }

    return itemUsedInTickets(root->left, itemID) ||
        itemUsedInTickets(root->right, itemID);
}

void addMenuItem() {
    cout << "\n--- Add Menu Item ---\n";

    int itemID = readInt("Enter Item ID: ");
    if (inputClosed) return;

    if (itemID <= 0) {
        cout << "Item ID must be positive.\n";
        return;
    }

    if (searchMenuItem(itemID) != NULL) {
        cout << "This Item ID already exists.\n";
        return;
    }

    string name = readLine("Enter Item Name: ");
    if (inputClosed) return;

    double price = readDouble("Enter Item Price: ");
    if (inputClosed) return;

    if (price < 0) {
        cout << "Price cannot be negative.\n";
        return;
    }

    MenuNode* newNode = new MenuNode;
    newNode->itemID = itemID;
    newNode->name = name;
    newNode->price = price;
    newNode->next = NULL;

    if (menuHead == NULL) {
        menuHead = newNode;
    }
    else {
        MenuNode* temp = menuHead;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    cout << "Menu item added successfully.\n";
}

void displayMenuItems() {
    cout << "\n--- Restaurant Menu ---\n";

    if (menuHead == NULL) {
        cout << "The menu is empty.\n";
        return;
    }

    MenuNode* temp = menuHead;

    cout << left << setw(12) << "Item ID"
        << setw(25) << "Item Name"
        << right << setw(12) << "Price" << "\n";
    cout << "-------------------------------------------------\n";

    while (temp != NULL) {
        cout << left << setw(12) << temp->itemID
            << setw(25) << temp->name
            << right << setw(12) << fixed << setprecision(2)
            << temp->price << "\n";
        temp = temp->next;
    }

    cout << "Number of menu items: " << menuSize() << "\n";
}

void searchMenuItemByID() {
    cout << "\n--- Search Menu Item (Linear Search) ---\n";

    int itemID = readInt("Enter Item ID: ");
    if (inputClosed) return;

    MenuNode* found = searchMenuItem(itemID);

    if (found == NULL) {
        cout << "Menu item was not found.\n";
    }
    else {
        cout << "Item ID: " << found->itemID << "\n";
        cout << "Name: " << found->name << "\n";
        cout << "Price: " << fixed << setprecision(2) << found->price << "\n";
    }
}

void updateMenuItem() {
    cout << "\n--- Update Menu Item ---\n";

    int itemID = readInt("Enter Item ID: ");
    if (inputClosed) return;

    MenuNode* found = searchMenuItem(itemID);

    if (found == NULL) {
        cout << "Menu item was not found.\n";
        return;
    }

    string newName = readLine("Enter the new item name: ");
    if (inputClosed) return;

    double newPrice = readDouble("Enter the new price: ");
    if (inputClosed) return;

    if (newPrice < 0) {
        cout << "Price cannot be negative. No changes were made.\n";
        return;
    }

    found->name = newName;
    found->price = newPrice;

    cout << "Menu item updated. New orders will use the new name and price.\n";
}

void deleteMenuItem() {
    cout << "\n--- Delete Menu Item ---\n";

    int itemID = readInt("Enter Item ID: ");
    if (inputClosed) return;

    if (menuHead == NULL) {
        cout << "The menu is empty.\n";
        return;
    }

    if (itemUsedInTickets(ticketRoot, itemID)) {
        cout << "This item is used by a saved ticket and cannot be deleted.\n";
        return;
    }

    MenuNode* temp = menuHead;
    MenuNode* previous = NULL;

    while (temp != NULL && temp->itemID != itemID) {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Menu item was not found.\n";
        return;
    }

    if (previous == NULL) {
        menuHead = temp->next;
    }
    else {
        previous->next = temp->next;
    }

    delete temp;
    cout << "Menu item deleted successfully.\n";
}

bool isQueueEmpty() {
    return front == NULL;
}

int queueSize() {
    int count = 0;
    QueueNode* temp = front;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    return count;
}

void enqueueTicket(Ticket ticket) {
    QueueNode* newNode = new QueueNode;
    newNode->data = ticket;
    newNode->next = NULL;

    if (rear == NULL) {
        front = newNode;
        rear = newNode;
    }
    else {
        rear->next = newNode;
        rear = newNode;
    }
}

bool dequeueTicket(Ticket& ticket) {
    if (isQueueEmpty()) {
        return false;
    }

    QueueNode* temp = front;
    ticket = temp->data;
    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    delete temp;
    return true;
}

bool peekQueue(Ticket& ticket) {
    if (isQueueEmpty()) {
        return false;
    }

    ticket = front->data;
    return true;
}

bool removeWaitingTicket(int ticketID) {
    QueueNode* temp = front;
    QueueNode* previous = NULL;

    while (temp != NULL && temp->data.ticketID != ticketID) {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        return false;
    }

    if (previous == NULL) {
        front = temp->next;
    }
    else {
        previous->next = temp->next;
    }

    if (temp == rear) {
        rear = previous;
    }

    if (front == NULL) {
        rear = NULL;
    }

    delete temp;
    return true;
}

void displayWaitingTickets() {
    cout << "\n--- Waiting Orders (Queue: First In, First Out) ---\n";

    if (isQueueEmpty()) {
        cout << "There are no waiting orders.\n";
        return;
    }

    QueueNode* temp = front;

    while (temp != NULL) {
        cout << "Ticket ID: " << temp->data.ticketID
            << " | Item: " << temp->data.itemName
            << " | Quantity: " << temp->data.quantity
            << " | Total: " << fixed << setprecision(2)
            << temp->data.totalPrice << "\n";
        temp = temp->next;
    }

    cout << "Waiting order count: " << queueSize() << "\n";
}

bool isStackEmpty() {
    return top == NULL;
}

int stackSize() {
    int count = 0;
    StackNode* temp = top;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    return count;
}

void pushCompletedOrder(Ticket ticket) {
    StackNode* newNode = new StackNode;
    newNode->data = ticket;
    newNode->next = top;
    top = newNode;
}

bool popCompletedOrder(Ticket& ticket) {
    if (isStackEmpty()) {
        return false;
    }

    StackNode* temp = top;
    ticket = temp->data;
    top = top->next;
    delete temp;
    return true;
}

bool peekCompletedOrder(Ticket& ticket) {
    if (isStackEmpty()) {
        return false;
    }

    ticket = top->data;
    return true;
}

void displayCompletedOrders() {
    cout << "\n--- Recent Completed Orders (Stack: Newest First) ---\n";

    if (isStackEmpty()) {
        cout << "There are no completed orders in the history.\n";
        return;
    }

    StackNode* temp = top;

    while (temp != NULL) {
        cout << "Ticket ID: " << temp->data.ticketID
            << " | Item: " << temp->data.itemName
            << " | Quantity: " << temp->data.quantity
            << " | Total: " << fixed << setprecision(2)
            << temp->data.totalPrice << "\n";
        temp = temp->next;
    }

    cout << "Completed order history count: " << stackSize() << "\n";
}

BSTNode* searchTicket(BSTNode* root, int ticketID) {
    if (root == NULL || root->data.ticketID == ticketID) {
        return root;
    }

    if (ticketID < root->data.ticketID) {
        return searchTicket(root->left, ticketID);
    }

    return searchTicket(root->right, ticketID);
}

BSTNode* insertTicket(BSTNode* root, Ticket ticket) {
    if (root == NULL) {
        BSTNode* newNode = new BSTNode;
        newNode->data = ticket;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (ticket.ticketID < root->data.ticketID) {
        root->left = insertTicket(root->left, ticket);
    }
    else if (ticket.ticketID > root->data.ticketID) {
        root->right = insertTicket(root->right, ticket);
    }

    return root;
}

BSTNode* findSmallest(BSTNode* root) {
    BSTNode* temp = root;

    while (temp != NULL && temp->left != NULL) {
        temp = temp->left;
    }

    return temp;
}

BSTNode* deleteTicket(BSTNode* root, int ticketID) {
    if (root == NULL) {
        return root;
    }

    if (ticketID < root->data.ticketID) {
        root->left = deleteTicket(root->left, ticketID);
    }
    else if (ticketID > root->data.ticketID) {
        root->right = deleteTicket(root->right, ticketID);
    }
    else {
        if (root->left == NULL) {
            BSTNode* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == NULL) {
            BSTNode* temp = root->left;
            delete root;
            return temp;
        }

        BSTNode* temp = findSmallest(root->right);
        root->data = temp->data;
        root->right = deleteTicket(root->right, temp->data.ticketID);
    }

    return root;
}

int treeSize(BSTNode* root) {
    if (root == NULL) {
        return 0;
    }

    return 1 + treeSize(root->left) + treeSize(root->right);
}

void inorderTickets(BSTNode* root) {
    if (root == NULL) {
        return;
    }

    inorderTickets(root->left);
    cout << "Ticket ID: " << root->data.ticketID
        << " | Item: " << root->data.itemName
        << " | Status: " << (root->data.completed ? "Completed" : "Waiting")
        << "\n";
    inorderTickets(root->right);
}

void preorderTickets(BSTNode* root) {
    if (root == NULL) {
        return;
    }

    cout << "Ticket ID: " << root->data.ticketID
        << " | Item: " << root->data.itemName
        << " | Status: " << (root->data.completed ? "Completed" : "Waiting")
        << "\n";
    preorderTickets(root->left);
    preorderTickets(root->right);
}

void printTicket(Ticket ticket) {
    cout << "\nTicket ID: " << ticket.ticketID << "\n";
    cout << "Item ID: " << ticket.itemID << "\n";
    cout << "Item Name: " << ticket.itemName << "\n";
    cout << "Quantity: " << ticket.quantity << "\n";
    cout << "Total Price: " << fixed << setprecision(2)
        << ticket.totalPrice << "\n";
    cout << "Status: " << (ticket.completed ? "Completed" : "Waiting") << "\n";
}

void placeNewOrder() {
    cout << "\n--- Place New Order ---\n";

    if (menuHead == NULL) {
        cout << "The menu is empty. Add menu items first.\n";
        return;
    }

    displayMenuItems();

    int ticketID = readInt("Enter Ticket ID: ");
    if (inputClosed) return;

    if (ticketID <= 0) {
        cout << "Ticket ID must be positive.\n";
        return;
    }

    if (searchTicket(ticketRoot, ticketID) != NULL) {
        cout << "This Ticket ID already exists.\n";
        return;
    }

    int itemID = readInt("Enter Menu Item ID: ");
    if (inputClosed) return;

    MenuNode* selectedItem = searchMenuItem(itemID);

    if (selectedItem == NULL) {
        cout << "Menu item was not found. The order was not placed.\n";
        return;
    }

    int quantity = readInt("Enter Quantity: ");
    if (inputClosed) return;

    if (quantity <= 0) {
        cout << "Quantity must be greater than zero.\n";
        return;
    }

    Ticket newTicket;
    newTicket.ticketID = ticketID;
    newTicket.itemID = selectedItem->itemID;
    newTicket.itemName = selectedItem->name;
    newTicket.quantity = quantity;
    newTicket.totalPrice = selectedItem->price * quantity;
    newTicket.completed = false;

    enqueueTicket(newTicket);
    ticketRoot = insertTicket(ticketRoot, newTicket);

    cout << "Order added to the Queue and saved in the BST.\n";
    printTicket(newTicket);
}

void showNextOrder() {
    cout << "\n--- Next Waiting Order ---\n";

    Ticket ticket;

    if (!peekQueue(ticket)) {
        cout << "The Queue is empty.\n";
        return;
    }

    printTicket(ticket);
}

void completeNextOrder() {
    cout << "\n--- Complete Next Order ---\n";

    Ticket ticket;

    if (!dequeueTicket(ticket)) {
        cout << "The Queue is empty. There is no order to complete.\n";
        return;
    }

    ticket.completed = true;

    BSTNode* found = searchTicket(ticketRoot, ticket.ticketID);
    if (found != NULL) {
        found->data.completed = true;
    }

    pushCompletedOrder(ticket);

    cout << "Order completed, removed from the Queue and pushed onto the Stack.\n";
    printTicket(ticket);
}

void cancelWaitingOrder() {
    cout << "\n--- Cancel Waiting Order ---\n";

    int ticketID = readInt("Enter Ticket ID to cancel: ");
    if (inputClosed) return;

    BSTNode* found = searchTicket(ticketRoot, ticketID);

    if (found == NULL) {
        cout << "Ticket was not found.\n";
        return;
    }

    if (found->data.completed) {
        cout << "This order is already completed and cannot be cancelled.\n";
        return;
    }

    if (removeWaitingTicket(ticketID)) {
        ticketRoot = deleteTicket(ticketRoot, ticketID);
        cout << "Waiting order cancelled and removed from the Queue and BST.\n";
    }
    else {
        cout << "The ticket is not in the waiting Queue.\n";
    }
}

void searchTicketByID() {
    cout << "\n--- Search Ticket in BST ---\n";

    int ticketID = readInt("Enter Ticket ID: ");
    if (inputClosed) return;

    BSTNode* found = searchTicket(ticketRoot, ticketID);

    if (found == NULL) {
        cout << "Ticket was not found.\n";
    }
    else {
        printTicket(found->data);
    }
}

void showCounts() {
    cout << "\n--- Current Counts ---\n";
    cout << "Menu items: " << menuSize() << "\n";
    cout << "Waiting orders in Queue: " << queueSize() << "\n";
    cout << "Completed orders in Stack history: " << stackSize() << "\n";
    cout << "Saved tickets in BST: " << treeSize(ticketRoot) << "\n";

    cout << "Menu empty: " << (menuHead == NULL ? "Yes" : "No") << "\n";
    cout << "Queue empty: " << (isQueueEmpty() ? "Yes" : "No") << "\n";
    cout << "Stack empty: " << (isStackEmpty() ? "Yes" : "No") << "\n";
    cout << "BST empty: " << (ticketRoot == NULL ? "Yes" : "No") << "\n";
}

void displayMainMenu() {
    cout << "\n===============================================\n";
    cout << "          RESTAURANT KITCHEN TRACKER           \n";
    cout << "===============================================\n";
    cout << "1. Add Menu Item (Linked List)\n";
    cout << "2. Display Menu Items\n";
    cout << "3. Search Menu Item (Linear Search)\n";
    cout << "4. Update Menu Item\n";
    cout << "5. Delete Menu Item\n";
    cout << "6. Place New Order (Queue + BST)\n";
    cout << "7. Display Waiting Orders (Queue)\n";
    cout << "8. Show Next Waiting Order (Front / Peek)\n";
    cout << "9. Complete Next Order (Dequeue + Push)\n";
    cout << "10. Cancel Waiting Order (Queue + BST Delete)\n";
    cout << "11. Display Completed Orders (Stack)\n";
    cout << "12. Show Latest Completed Order (Peek)\n";
    cout << "13. Remove Latest Order from History (Pop)\n";
    cout << "14. Search Ticket by ID (BST)\n";
    cout << "15. Display Tickets Inorder (BST)\n";
    cout << "16. Display Tickets Preorder (BST)\n";
    cout << "17. Show Current Counts and Empty States\n";
    cout << "18. Exit\n";
    cout << "===============================================\n";
}

int main() {
    int choice = 0;
    Ticket ticket;

    do {
        displayMainMenu();
        choice = readInt("Enter your choice: ");

        if (inputClosed) {
            break;
        }

        switch (choice) {
        case 1:
            addMenuItem();
            break;
        case 2:
            displayMenuItems();
            break;
        case 3:
            searchMenuItemByID();
            break;
        case 4:
            updateMenuItem();
            break;
        case 5:
            deleteMenuItem();
            break;
        case 6:
            placeNewOrder();
            break;
        case 7:
            displayWaitingTickets();
            break;
        case 8:
            showNextOrder();
            break;
        case 9:
            completeNextOrder();
            break;
        case 10:
            cancelWaitingOrder();
            break;
        case 11:
            displayCompletedOrders();
            break;
        case 12:
            if (peekCompletedOrder(ticket)) {
                printTicket(ticket);
            }
            else {
                cout << "The Stack is empty.\n";
            }
            break;
        case 13:
            if (popCompletedOrder(ticket)) {
                cout << "Removed from the recent-history Stack:\n";
                printTicket(ticket);
                cout << "The ticket remains saved in the BST.\n";
            }
            else {
                cout << "The Stack is empty.\n";
            }
            break;
        case 14:
            searchTicketByID();
            break;
        case 15:
            if (ticketRoot == NULL) {
                cout << "The BST is empty.\n";
            }
            else {
                cout << "\n--- BST Inorder Traversal ---\n";
                inorderTickets(ticketRoot);
            }
            break;
        case 16:
            if (ticketRoot == NULL) {
                cout << "The BST is empty.\n";
            }
            else {
                cout << "\n--- BST Preorder Traversal ---\n";
                preorderTickets(ticketRoot);
            }
            break;
        case 17:
            showCounts();
            break;
        case 18:
            cout << "Exiting Restaurant Kitchen Tracker.\n";
            break;
        default:
            cout << "Invalid choice. Enter a number from 1 to 18.\n";
        }

    } while (choice != 18 && !inputClosed);

    return 0;
}
