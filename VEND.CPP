#include <iostream>
#include <string>
#include <iomanip> // Required for fixed and setprecision (formatting currency)

using namespace std;

// Class representing a product in the vending machine (OOP)
class Product {
public:
    string name;  // Name of the item
    double price; // Price per unit
    int stock;    // Number of units available

    // Method to display product details in a formatted list
    void display(int code) {
        // Output format: 1. Water - GBP1.00
        cout << code << ". " << name << " - GBP" << fixed << setprecision(2) << price;
        
        // Append out-of-stock warning if stock is zero
        if (stock <= 0) cout << " (OUT OF STOCK)";
        cout << endl;
    }
};

int main() {
    // Initialize an array of Product objects (the machine's inventory)
    Product menu[5] = {
        {"Water", 1.00, 10},
        {"Coke", 2.00, 5},
        {"Chocolate", 1.20, 8},
        {"Crisps", 0.90, 3},
        {"Coffee", 2.00, 5}
    };

    // Parallel array to keep track of how many of each item the user picks
    // cart[0] corresponds to menu[0], and so on.
    int cart[5] = {0}; 
    int choice, qty;
    char continueShopping;

    cout << "\n--- WELCOME TO THE VENDING MACHINE MENU ---\n";

    // Main shopping loop
    do {
        // Step 1: Display all available products
        for (int i = 0; i < 5; i++) {
            menu[i].display(i + 1);
        }

        cout << "\nEnter item code (1-5): ";
        cin >> choice;

        // Input validation for item selection
        if (choice < 1 || choice > 5) {
            cout << "Invalid selection.\n";
        } else {
            // Use a reference to the selected product for cleaner code
            Product &selected = menu[choice - 1];

            // Check if product is available
            if (selected.stock <= 0) {
                cout << "Sorry, " << selected.name << " is sold out!\n";
            } else {
                cout << "Enter quantity: ";
                cin >> qty;

                // Validate quantity against available stock
                if (qty <= 0) {
                    cout << "Invalid quantity.\n";
                } else if (qty > selected.stock) {
                    cout << "Only " << selected.stock << " available.\n";
                } else {
                    // Record selection in the cart array
                    cart[choice - 1] += qty; 
                    cout << qty << " x " << selected.name << " added to cart.\n";
                }
            }
        }

        // Ask user if they want to repeat the loop
        cout << "\nWould you like to add more items? (y/n): ";
        cin >> continueShopping;

    } while (continueShopping == 'y' || continueShopping == 'Y');

    // --- Checkout Process ---
    double total = 0;
    cout << "\n--- CHECKOUT ---\n";
    
    // Calculate total cost and display summary of items in the cart
    for (int i = 0; i < 5; i++) {
        if (cart[i] > 0) {
            double itemTotal = menu[i].price * cart[i];
            cout << cart[i] << " x " << menu[i].name 
                 << " = GBP" << fixed << setprecision(2) << itemTotal << endl;
            total += itemTotal;
        }
    }

    cout << "TOTAL: GBP" << fixed << setprecision(2) << total << endl;

    // Payment Handling
    double userMoney;
    cout << "Insert money: GBP";
    cin >> userMoney;

    // Check if the user has provided enough money
    if (userMoney >= total) {
        double change = userMoney - total;

        // Transaction successful: Deduct the purchased quantities from the actual stock
        for (int i = 0; i < 5; i++) {
            menu[i].stock -= cart[i];
        }

        cout << "\nSUCCESS: Items dispensed.\n";
        cout << "Your change: GBP" << fixed << setprecision(2) << change << endl;
    } else {
        // Transaction failed: Refund user
        cout << "Insufficient funds. GBP" << userMoney << " returned.\n";
    }

    cout << "Thank you for using the Vending Machine!" << endl;
    return 0;
}