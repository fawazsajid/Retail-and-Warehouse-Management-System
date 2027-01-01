#include <iostream>
#include <vector>
#include <string>

using namespace std;

// 1. Structure to hold details of one product
struct Product {
    int id;
    string name;
    double price;
    int warehouseStock;
    int shopStock;
};

// A list (vector) to store all our products
vector<Product> inventory;

// Function to find a product's position in the list using its ID
int findProduct(int searchId) {
    for (int i = 0; i < inventory.size(); i++) {
        if (inventory[i].id == searchId) {
            return i; // Return the index if found
        }
    }
    return -1; // Return -1 if not found
}

// 2. Add a new product
void addProduct() {
    Product p;
    cout << "\n--- Add Product ---\n";
    cout << "Enter ID: ";
    cin >> p.id;
    cout << "Enter Name (no spaces, e.g. Milk): ";
    cin >> p.name;
    cout << "Enter Price: ";
    cin >> p.price;
    cout << "Enter Warehouse Stock: ";
    cin >> p.warehouseStock;
    cout << "Enter Shop Stock: ";
    cin >> p.shopStock;

    inventory.push_back(p); // Add to the list
    cout << "Product added!\n";
}

// 3. Show all products
void viewInventory() {
    cout << "\n--- Inventory List ---\n";
    if (inventory.empty()) {
        cout << "No products yet.\n";
        return;
    }

    for (int i = 0; i < inventory.size(); i++) {
        cout << "ID: " << inventory[i].id
             << " | Name: " << inventory[i].name
             << " | Price: $" << inventory[i].price
             << " | Warehouse: " << inventory[i].warehouseStock
             << " | Shop: " << inventory[i].shopStock << "\n";
    }
}

// 4. Add more stock to the warehouse
void restockWarehouse() {
    int id, qty;
    cout << "\n--- Restock Warehouse ---\n";
    cout << "Enter Product ID: ";
    cin >> id;

    int index = findProduct(id);
    if (index == -1) {
        cout << "Product not found!\n";
        return;
    }

    cout << "How many items to add? ";
    cin >> qty;
    inventory[index].warehouseStock += qty;
    cout << "Warehouse updated!\n";
}

// 5. Move items from Warehouse to Retail Shop
void moveToShop() {
    int id, qty;
    cout << "\n--- Move to Shop ---\n";
    cout << "Enter Product ID: ";
    cin >> id;

    int index = findProduct(id);
    if (index == -1) {
        cout << "Product not found!\n";
        return;
    }

    cout << "Available in Warehouse: " << inventory[index].warehouseStock << "\n";
    cout << "How many to move to Shop? ";
    cin >> qty;

    if (qty > inventory[index].warehouseStock) {
        cout << "Not enough stock in warehouse!\n";
    } else {
        inventory[index].warehouseStock -= qty;
        inventory[index].shopStock += qty;
        cout << "Moved successfully!\n";
    }
}

// 6. Sell an item to a customer
void sellProduct() {
    int id, qty;
    cout << "\n--- Sell Product ---\n";
    cout << "Enter Product ID: ";
    cin >> id;

    int index = findProduct(id);
    if (index == -1) {
        cout << "Product not found!\n";
        return;
    }

    cout << "Available in Shop: " << inventory[index].shopStock << "\n";
    cout << "How many to sell? ";
    cin >> qty;

    if (qty > inventory[index].shopStock) {
        cout << "Not enough stock in shop!\n";
    } else {
        inventory[index].shopStock -= qty;
        double total = qty * inventory[index].price;
        cout << "Sold! Total Bill: $" << total << "\n";
    }
}

// Main menu loop
int main() {
    int choice;

    do {
        cout << "\n=== SIMPLE RETAIL & WAREHOUSE ===\n";
        cout << "1. Add Product\n";
        cout << "2. View Inventory\n";
        cout << "3. Restock Warehouse\n";
        cout << "4. Move Stock (Warehouse -> Shop)\n";
        cout << "5. Sell Product\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewInventory(); break;
            case 3: restockWarehouse(); break;
            case 4: moveToShop(); break;
            case 5: sellProduct(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
