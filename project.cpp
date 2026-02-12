#include <iostream>
#include <vector>
#include <limits> // For input validation
using namespace std;

// Product structure
struct Product {
    int id;
    string name;
    int quantity;
    double price;
};

// Function prototypes
void addProduct(vector<Product>& inventory);
void removeProduct(vector<Product>& inventory);
void showInventory(const vector<Product>& inventory);
void updateQuantity(vector<Product>& inventory);
void calculateTotalValue(const vector<Product>& inventory);
int getValidInt(string prompt);
double getValidDouble(string prompt);

int main() {
    vector<Product> inventory;
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "      Simple Inventory System\n";
        cout << "====================================\n";
        cout << "1. Add Product\n";
        cout << "2. Remove Product\n";
        cout << "3. Show Inventory\n";
        cout << "4. Update Quantity\n";
        cout << "5. Total Inventory Value\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        choice = getValidInt("");

        switch(choice) {
            case 1: addProduct(inventory); break;
            case 2: removeProduct(inventory); break;
            case 3: showInventory(inventory); break;
            case 4: updateQuantity(inventory); break;
            case 5: calculateTotalValue(inventory); break;
            case 0: cout << "Exiting... Thank you!\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while(choice != 0);

    return 0;
}

// Function to get valid integer input
int getValidInt(string prompt) {
    int value;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        cin >> value;
        if(cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear input buffer
            return value;
        }
    }
}

// Function to get valid double input
double getValidDouble(string prompt) {
    double value;
    while (true) {
        if (!prompt.empty()) cout << prompt;
        cin >> value;
        if(cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a valid number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Add product
void addProduct(vector<Product>& inventory) {
    Product p;
    p.id = getValidInt("Enter Product ID: ");
    cout << "Enter Product Name: ";
    getline(cin, p.name);
    p.quantity = getValidInt("Enter Quantity: ");
    p.price = getValidDouble("Enter Price: ");

    inventory.push_back(p);
    cout << "✅ Product added successfully!\n";
}

// Remove product
void removeProduct(vector<Product>& inventory) {
    if(inventory.empty()) { 
        cout << "Inventory is empty! Nothing to remove.\n"; 
        return;
    }

    int id = getValidInt("Enter Product ID to remove: ");

    for(size_t i = 0; i < inventory.size(); i++) {
        if(inventory[i].id == id) {
            inventory.erase(inventory.begin() + i);
            cout << "✅ Product removed successfully!\n";
            return;
        }
    }
    cout << "❌ Product not found!\n";
}

// Show inventory
void showInventory(const vector<Product>& inventory) {
    cout << "\n--- Current Inventory ---\n";
    if(inventory.empty()) { 
        cout << "Inventory is empty!\n"; 
        return; 
    }
    cout << "ID\tName\t\tQuantity\tPrice\n";
    cout << "----------------------------------------\n";
    for(const auto& p : inventory) {
        cout << p.id << "\t" << p.name << "\t\t" << p.quantity << "\t\t$" << p.price << endl;
    }
}

// Update quantity
void updateQuantity(vector<Product>& inventory) {
    if(inventory.empty()) { 
        cout << "Inventory is empty! Nothing to update.\n"; 
        return; 
    }

    int id = getValidInt("Enter Product ID to update: ");
    for(auto& p : inventory) {
        if(p.id == id) {
            int qty = getValidInt("Enter new quantity: ");
            p.quantity = qty;
            cout << "✅ Quantity updated successfully!\n";
            return;
        }
    }
    cout << "❌ Product not found!\n";
}

// Calculate total inventory value
void calculateTotalValue(const vector<Product>& inventory) {
    if(inventory.empty()) { 
        cout << "Inventory is empty!\n"; 
        return; 
    }

    double total = 0;
    for(const auto& p : inventory) {
        total += p.price * p.quantity;
    }
    cout << "💰 Total Inventory Value: $" << total << endl;
}
