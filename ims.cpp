#include <iostream>
#include <string>
using namespace std;

class Item {
private:
    string name;
    int quantity;
    double unitPrice;

public:
    Item() : name(""), quantity(0), unitPrice(0.0) {}

    Item(const string& itemName, int itemQuantity, double itemUnitPrice)
        : name(itemName), quantity(itemQuantity), unitPrice(itemUnitPrice) {}

    string getName() const {
        return name;
    }

    int getQuantity() const {
        return quantity;
    }

    double getUnitPrice() const {
        return unitPrice;
    }

    double getTotalValue() const {
        return quantity * unitPrice;
    }

    bool updateQuantity(int change) {
        if (quantity + change < 0) {
            return false;
        }
        quantity += change;
        return true;
    }

    void display() const {
        cout << "Item: " << name
            << " | Qty: " << quantity
            << " | Price: " << unitPrice << " EGP"
            << " | Total: " << getTotalValue() << " EGP\n";
    }
};

class InventoryManagementSystem {
private:
    static const int MAX_ITEMS = 100;
    Item items[MAX_ITEMS];
    int itemCount;

    string readLine() const {
        string line;
        getline(cin >> ws, line);
        return line;
    }

    int findItemIndexByName(const string& name) const {
        for (int i = 0; i < itemCount; i++) {
            if (items[i].getName() == name) {
                return i;
            }
        }
        return -1;
    }

    void showMenu() const {
        cout << "\n=== Inventory Management System ===\n";
        cout << "1. Add Item\n";
        cout << "2. Remove Item\n";
        cout << "3. Update Quantity\n";
        cout << "4. Search Item\n";
        cout << "5. Display Inventory\n";
        cout << "6. Exit\n";
        cout << "Choose an option: ";
    }

    void addItem() {
        if (itemCount >= MAX_ITEMS) {
            return;
        }

        cout << "Enter item name: ";
        string name = readLine();

        cout << "Enter quantity: ";
        int quantity;
        cin >> quantity;

        if (quantity < 0) {
            return;
        }

        cout << "Enter unit price: ";
        double unitPrice;
        cin >> unitPrice;

        if (unitPrice < 0) {
            return;
        }

        items[itemCount] = Item(name, quantity, unitPrice);
        itemCount++;
        cout << "Item \"" << name << "\" added.\n";
    }

    void removeItem() {
        cout << "Enter item name: ";
        string name = readLine();

        int idx = findItemIndexByName(name);
        if (idx == -1) {
            return;
        }

        for (int i = idx; i < itemCount - 1; i++) {
            items[i] = items[i + 1];
        }
        itemCount--;
    }

    void updateQuantity() {
        cout << "Enter item name: ";
        string name = readLine();

        int idx = findItemIndexByName(name);
        if (idx == -1) {
            return;
        }

        cout << "Enter quantity change: ";
        int change;
        cin >> change;

        if (items[idx].updateQuantity(change)) {
            cout << "Updated quantity: " << items[idx].getQuantity() << "\n";
        }
    }

    void searchItem() const {
        cout << "Enter item name: ";
        string name = readLine();

        int idx = findItemIndexByName(name);
        if (idx != -1) {
            items[idx].display();
        }
    }

    void displayInventory() const {
        double totalStockValue = 0.0;
        for (int i = 0; i < itemCount; i++) {
            items[i].display();
            totalStockValue += items[i].getTotalValue();
        }
        cout << "Total stock value: " << totalStockValue << " EGP\n";
    }

public:
    InventoryManagementSystem() : itemCount(0) {}

    void run() {
        int choice;
        while (true) {
            showMenu();
            cin >> choice;

            if (choice == 1) {
                addItem();
            } else if (choice == 2) {
                removeItem();
            } else if (choice == 3) {
                updateQuantity();
            } else if (choice == 4) {
                searchItem();
            } else if (choice == 5) {
                displayInventory();
            } else if (choice == 6) {
                cout << "Goodbye!\n";
                break;
            }
        }
    }
};

int main() {
    InventoryManagementSystem inventory;
    inventory.run();
    return 0;
}