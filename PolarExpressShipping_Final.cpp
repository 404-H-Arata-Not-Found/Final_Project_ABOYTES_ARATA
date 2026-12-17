#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int INVENTORY_SIZE = 15;
const int LOCATION_COUNT = 8;
const int INF = 1000000;
const double SHIPPING_RATE = 0.10; // NEW

// ==================== STRUCTS ====================
// UPDATED: Both customers and administrators are users.
struct User {
    int userID;
    string name;
    string city;
    bool admin;
    string tier; // NEW
};
struct OrderItem { int productID; int quantity; };
struct Order {
    int orderID;
    int customerID;
    OrderItem items[INVENTORY_SIZE];
    int itemCount;
    int priority;
    int destinationID;
    string tier;
    int distance;
    double shippingFee;
    double total;
};
struct Product { int id; string name; double price; int stock; };

// NEW: Distribution center information
struct Location { int locationID; string city; string state; };

// ==================== INVENTORY ====================
Product inventory[INVENTORY_SIZE] = {
    {101, "Christmas Lights", 19.99, 50},
    {102, "Teddy Bear", 24.99, 30},
    {103, "Toy Train", 49.99, 15},
    {104, "Ornament", 9.99, 100},
    {105, "Snow Globe", 14.99, 25},
    {106, "Gift Basket", 39.99, 20},
    {107, "Wrapping Paper", 4.99, 80},
    {108, "Christmas Sweater", 29.99, 10},
    {109, "Nutcracker", 34.99, 35},
    {110, "Christmas Wreath", 24.99, 40},
    {111, "Candy Canes", 3.99, 120},
    {112, "Christmas Stocking", 12.99, 60},
    {113, "Gingerbread House", 19.99, 45},
    {114, "Santa Hat", 7.99, 75},
    {115, "Christmas Tree", 89.99, 12}
};
int nextOrderID = 1001;

// NEW: Example accounts for role-based login.
const int USER_COUNT = 100;
int registeredUsers = 4;
User users[USER_COUNT] = {
    {1, "Customer One", "Moscow", false, "Basic"},
    {2, "Customer Two", "Pullman", false, "Polar"},
    {3, "Customer Three", "Lewiston", false, "Express"},
    {100, "Administrator", "Moscow", true, ""}
};

int searchUser(int userID) {
    for (int i = 0; i < registeredUsers; i++) {
        if (users[i].userID == userID) return i;
    }
    return -1;
}

void viewUsers(const User& user) {
    if (!user.admin) {
        cout << "Access denied. Administrator privileges required.\n";
        return;
    }

    cout << "\n===== REGISTERED USERS =====\n";
    cout << "Total Registered Users: " << registeredUsers << endl;

    for (int i = 0; i < registeredUsers; i++) {
        cout << "\nUser ID: " << users[i].userID << endl;
        cout << "Name: " << users[i].name << endl;
        cout << "City: " << users[i].city << endl;

        if (users[i].admin) {
            cout << "Role: Administrator\n";
        }
        else {
            cout << "Role: Customer\n";
            cout << "Membership Tier: " << users[i].tier << endl;
        }

        cout << "----------------------------\n";
    }
}

// ==================== NEW USER REGISTRATION ====================
void registerUser() {
    if (registeredUsers >= USER_COUNT) {
        cout << "User array is full. Registration unavailable.\n";
        return;
    }

    User newUser = {};
    cout << "\n===== NEW USER REGISTRATION =====\n";
    string remaining;
    getline(cin, remaining); // Remove the rest of the login input line.
    cout << "Enter your name: ";
    if (!getline(cin, newUser.name)) return;
    cout << "Enter your city: ";
    if (!getline(cin, newUser.city)) return;
    if (newUser.name.find_first_not_of(" \t\r") == string::npos ||
        newUser.city.find_first_not_of(" \t\r") == string::npos) {
        cout << "Name and city cannot be empty.\n";
        return;
    }

    int choice;
    cout << "1. Basic\n2. Polar\n3. Express\n";
    cout << "Choose your membership tier: ";
    if (!(cin >> choice)) return;
    switch (choice) {
        case 1: newUser.tier = "Basic"; break;
        case 2: newUser.tier = "Polar"; break;
        case 3: newUser.tier = "Express"; break;
        default:
            cout << "Invalid membership tier. Registration cancelled.\n";
            return;
    }

    newUser.userID = 1;
    while (searchUser(newUser.userID) != -1) {
        newUser.userID++;
    }
    newUser.admin = false;
    users[registeredUsers] = newUser;
    registeredUsers++;

    cout << "Registration successful!\n";
    cout << "Name: " << newUser.name << endl;
    cout << "Your user ID: " << newUser.userID << endl;
    cout << "Membership Tier: " << newUser.tier << endl;
    cout << "Use your new user ID to log in.\n";
}

// ==================== PRODUCT SORTING ====================
// Sort a copy of the inventory so the original array stays unchanged.
void sortPrice(Product products[]) {
    for (int i = 0; i < INVENTORY_SIZE - 1; i++) {
        for (int j = 0; j < INVENTORY_SIZE - i - 1; j++) {
            if (products[j].price > products[j + 1].price) {
                Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
}

void sortAlpha(Product products[]) {
    for (int i = 0; i < INVENTORY_SIZE - 1; i++) {
        for (int j = 0; j < INVENTORY_SIZE - i - 1; j++) {
            if (products[j].name > products[j + 1].name) {
                Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
}

void sortQuantity(Product products[]) {
    for (int i = 0; i < INVENTORY_SIZE - 1; i++) {
        for (int j = 0; j < INVENTORY_SIZE - i - 1; j++) {
            if (products[j].stock < products[j + 1].stock) {
                Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
}

// Customers and admins can choose how products are displayed.
void displayProducts() {
    Product products[INVENTORY_SIZE];
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        products[i] = inventory[i];
    }

    int choice;
    do {
        cout << "\n===== PRODUCT SORTING FILTERS =====\n";
        cout << "1. Original Product ID Order\n";
        cout << "2. Sort by Price (Low to High)\n";
        cout << "3. Sort Alphabetically (A-Z)\n";
        cout << "4. Sort by Stock Quantity (High to Low)\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) return;
        if (choice < 1 || choice > 4)
            cout << "Invalid selection. Try again.\n";
    } while (choice < 1 || choice > 4);

    switch (choice) {
        case 2: sortPrice(products); break;
        case 3: sortAlpha(products); break;
        case 4: sortQuantity(products); break;
    }

    cout << "\n===== PRODUCT INVENTORY =====\n";
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        cout << products[i].id << ". " << products[i].name
             << " - $" << products[i].price
             << " | Stock: " << products[i].stock << endl;
    }
}

// NEW: DISTRIBUTION CENTERS
Location locations[LOCATION_COUNT] = {
    {1, "Moscow", "Idaho"},
    {2, "Pullman", "Washington"},
    {3, "Lewiston", "Idaho"},
    {4, "Spokane", "Washington"},
    {5, "Coeur d'Alene", "Idaho"},
    {6, "Yakima", "Washington"},
    {7, "Boise", "Idaho"},
    {8, "Missoula", "Montana"}
};

// NEW: Weighted undirected graph (approximate miles).
// Zero means no direct connection, or the same location.
int locationGraph[LOCATION_COUNT][LOCATION_COUNT] = {
    // MOS PUL LEW SPO CDA YAK BOI MIS
    {  0,  9, 32, 79, 84,  0,  0,  0}, // Moscow
    {  9,  0,  0, 75,  0,  0,  0,  0}, // Pullman
    { 32,  0,  0,  0,  0,  0,268,217}, // Lewiston
    { 79, 75,  0,  0, 34,200,  0,  0}, // Spokane
    { 84,  0,  0, 34,  0,  0,  0,166}, // Coeur d'Alene
    {  0,  0,  0,200,  0,  0,  0,  0}, // Yakima
    {  0,  0,268,  0,  0,  0,  0,  0}, // Boise
    {  0,  0,217,  0,166,  0,  0,  0}  // Missoula
};

// NEW: Display available destinations.
void displayLocations() {
    cout << "\n===== SHIPPING DESTINATIONS =====\n";
    for (int i = 0; i < LOCATION_COUNT; i++) {
        cout << locations[i].locationID << ". "
             << locations[i].city << ", " << locations[i].state << endl;
    }
}

// NEW: Display weighted graph connections.
void displayLocationGraph() {
    cout << "\n===== DISTRIBUTION CENTER NETWORK =====\n";
    for (int i = 0; i < LOCATION_COUNT; i++) {
        cout << "\n" << locations[i].city << " connects to:\n";
        for (int j = 0; j < LOCATION_COUNT; j++) {
            if (locationGraph[i][j] > 0) {
                cout << "  " << locations[j].city << " - "
                     << locationGraph[i][j] << " miles\n";
            }
        }
    }
}

// ==================== SHORTEST DISTANCE (DIJKSTRA) ====================
int shortestDistance(int destinationID) {
    if (destinationID < 1 || destinationID > LOCATION_COUNT) return -1;
    int distance[LOCATION_COUNT];
    bool visited[LOCATION_COUNT] = {};
    for (int i = 0; i < LOCATION_COUNT; i++) distance[i] = INF;
    distance[0] = 0; // Moscow
    for (int i = 0; i < LOCATION_COUNT; i++) {
        int u = -1;
        for (int j = 0; j < LOCATION_COUNT; j++) {
            if (!visited[j] && (u == -1 || distance[j] < distance[u])) u = j;
        }
        if (u == -1 || distance[u] == INF) break;
        visited[u] = true;
        for (int v = 0; v < LOCATION_COUNT; v++) {
            int weight = locationGraph[u][v];
            if (!visited[v] && weight > 0 && distance[u] + weight < distance[v])
                distance[v] = distance[u] + weight;
        }
    }
    int result = distance[destinationID - 1];
    return result == INF ? -1 : result;
}

// ==================== DELIVERY PRIORITY QUEUE ====================
// Manual max heap: Express first, then oldest order ID.
vector<Order> deliveryHeap;

bool higherPriority(const Order& a, const Order& b) {
    if (a.priority != b.priority) return a.priority > b.priority;
    return a.orderID < b.orderID;
}

void enqueueDelivery(const Order& order) {
    deliveryHeap.push_back(order);
    int i = static_cast<int>(deliveryHeap.size()) - 1;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!higherPriority(deliveryHeap[i], deliveryHeap[parent])) break;
        Order temp = deliveryHeap[i];
        deliveryHeap[i] = deliveryHeap[parent];
        deliveryHeap[parent] = temp;
        i = parent;
    }
}

void deliverNextOrder() {
    if (deliveryHeap.empty()) {
        cout << "No pending deliveries.\n";
        return;
    }
    Order order = deliveryHeap[0];
    deliveryHeap[0] = deliveryHeap.back();
    deliveryHeap.pop_back();
    int i = 0;
    int size = static_cast<int>(deliveryHeap.size());
    while (true) {
        int best = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < size && higherPriority(deliveryHeap[left], deliveryHeap[best])) best = left;
        if (right < size && higherPriority(deliveryHeap[right], deliveryHeap[best])) best = right;
        if (best == i) break;
        Order temp = deliveryHeap[i];
        deliveryHeap[i] = deliveryHeap[best];
        deliveryHeap[best] = temp;
        i = best;
    }
    cout << "Delivered order #" << order.orderID << " | " << order.tier
         << " | " << locations[order.destinationID - 1].city << endl;
}

// ==================== PRODUCT SEARCH ====================
int searchProduct(int productID) {
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (inventory[i].id == productID) return i;
    }
    return -1;
}

// ==================== ORDER CREATION ====================
Order createOrder(const User& user) {
    Order order = {};
    order.orderID = nextOrderID;
    cout << "\n===== CREATE ORDER =====\n";
    // UPDATED: Use the logged-in customer ID automatically.
    order.customerID = user.userID;
    cout << "Customer ID: " << order.customerID << endl;
    displayProducts();
    if (cin.fail()) return order;
    cout << "\nNumber of different products (1-15): ";
    cin >> order.itemCount;
    if (order.itemCount <= 0 || order.itemCount > INVENTORY_SIZE) {
        cout << "Invalid number of products.\n";
        order.itemCount = 0;
        return order;
    }
    for (int i = 0; i < order.itemCount; i++) {
        cout << "\nItem #" << i + 1 << endl;
        cout << "Product ID: ";
        cin >> order.items[i].productID;
        cout << "Quantity: ";
        cin >> order.items[i].quantity;
    }
    order.tier = user.tier;
    order.priority = (user.tier == "Express") ? 2 : 1;
    cout << "Shipping Tier: " << order.tier << endl;
    displayLocations(); // NEW
    cout << "Select destination ID: ";
    cin >> order.destinationID;
    return order;
}

// ==================== ORDER PROCESSING ====================
bool processOrder(Order& order) {
    if (order.customerID <= 0) {
        cout << "Invalid customer ID.\n"; return false;
    }
    if (order.itemCount <= 0 || order.itemCount > INVENTORY_SIZE) {
        cout << "Invalid number of items.\n"; return false;
    }
    if (order.priority < 1 || order.priority > 2) {
        cout << "Invalid priority.\n"; return false;
    }
    if (order.destinationID < 1 || order.destinationID > LOCATION_COUNT) {
        cout << "Invalid destination ID.\n"; return false;
    }
    order.distance = shortestDistance(order.destinationID);
    if (order.distance < 0) {
        cout << "No shipping route available.\n"; return false;
    }
    order.shippingFee = (order.tier == "Basic") ? order.distance * SHIPPING_RATE : 0.0;
    double total = 0;
    int productIndexes[INVENTORY_SIZE];
    // Validate every item before changing stock.
    for (int i = 0; i < order.itemCount; i++) {
        int index = searchProduct(order.items[i].productID);
        if (index == -1) {
            cout << "Product not found.\n"; return false;
        }
        if (order.items[i].quantity <= 0) {
            cout << "Invalid quantity.\n"; return false;
        }
        for (int j = 0; j < i; j++) {
            if (order.items[i].productID == order.items[j].productID) {
                cout << "Duplicate product ID.\n";
                cout << "Combine quantities into one item.\n";
                return false;
            }
        }
        if (order.items[i].quantity > inventory[index].stock) {
            cout << "Insufficient stock for " << inventory[index].name << ".\n";
            return false;
        }
        productIndexes[i] = index;
        total += inventory[index].price * order.items[i].quantity;
    }
    cout << "\n===== ORDER ACCEPTED =====\n";
    cout << "Order ID: " << order.orderID << endl;
    cout << "Customer ID: " << order.customerID << endl;
    // Deduct stock only after all items pass validation.
    for (int i = 0; i < order.itemCount; i++) {
        int index = productIndexes[i];
        inventory[index].stock -= order.items[i].quantity;
        double subtotal = inventory[index].price * order.items[i].quantity;
        cout << "\nProduct: " << inventory[index].name << endl;
        cout << "Quantity: " << order.items[i].quantity << endl;
        cout << "Subtotal: $" << subtotal << endl;

    }
    cout << "\nPriority: " << order.priority << endl;
    // UPDATED: Display origin and destination names.
    cout << "Shipping Origin: " << locations[0].city << ", "
         << locations[0].state << endl;
    cout << "Shipping Destination: " << locations[order.destinationID - 1].city
         << ", " << locations[order.destinationID - 1].state << endl;
    order.total = total + order.shippingFee;
    cout << "Shipping Tier: " << order.tier << endl;
    cout << "Shipping Distance: " << order.distance << " miles\n";
    cout << "Product Subtotal: $" << total << endl;
    cout << "Shipping Fee: $" << order.shippingFee << endl;
    cout << "Total Cost: $" << order.total << endl;
    enqueueDelivery(order);
    cout << "Order added to delivery priority queue.\n";
    return true;
}

// ==================== CUSTOMER MENU ====================
void customerMenu(const User& user) {
    if (user.admin) return;
    int choice = -1;
    do {
        cout << "\n===== CUSTOMER MENU =====\n";
        cout << "Membership Tier: " << user.tier << endl;
        cout << "1. View Products\n";
        cout << "2. Place an Order\n";
        cout << "3. View Shipping Destinations\n";
        cout << "0. Log Out\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) return;
        switch (choice) {
            case 1:
                displayProducts();
                break;
            case 2: {
                Order order = createOrder(user);
                if (cin.fail()) return;
                if (processOrder(order)) nextOrderID++;
                break;
            }
            case 3:
                displayLocations();
                break;
            case 0:
                cout << "Logged out.\n";
                break;
            default:
                cout << "Invalid selection.\n";
        }
    } while (choice != 0);
}

// ==================== ADMIN MENU ====================
void adminMenu(const User& user) {
    if (!user.admin) return;
    int choice = -1;
    do {
        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. View Inventory and Stock\n";
        cout << "2. View Shipping Destinations\n";
        cout << "3. View Distribution Center Network\n";
        cout << "4. Deliver Next Order\n";
        cout << "5. View Registered Users\n";
        cout << "Pending deliveries: " << deliveryHeap.size() << endl;
        cout << "0. Log Out\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) return;
        switch (choice) {
            case 1:
                displayProducts();
                break;
            case 2:
                displayLocations();
                break;
            case 3:
                displayLocationGraph();
                break;
            case 4:
                deliverNextOrder();
                break;
            case 5:
                viewUsers(user);
                break;
            case 0:
                cout << "Logged out.\n";
                break;
            default:
                cout << "Invalid selection.\n";
        }
    } while (choice != 0);
}

// ==================== MAIN / LOGIN ====================
int main() {
    cout.setf(ios::fixed);
    cout.precision(2);
    int userID;
    while (true) {
        cout << "\n===== POLAR EXPRESS SHIPPING =====\n";
        cout << "Enter user ID to log in (-1 to register, 0 to exit): ";
        if (!(cin >> userID)) {
            cout << "Invalid input.\n";
            return 1;
        }
        if (userID == 0) break;
        if (userID == -1) {
            registerUser();
            if (cin.fail()) {
                cout << "Invalid input.\n";
                return 1;
            }
            continue;
        }
        int index = searchUser(userID);
        if (index == -1) {
            cout << "User not found.\n";
            continue;
        }
        cout << "Welcome, " << users[index].name << "!\n";
        // NEW: The stored Boolean determines the menu.
        if (users[index].admin) {
            adminMenu(users[index]);
        } else {
            customerMenu(users[index]);
        }
        if (cin.fail()) {
            cout << "Invalid input.\n";
            return 1;
        }
    }
    cout << "Thank you for using Polar Express Shipping!\n";
    return 0;
}
