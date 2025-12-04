#include <iostream>
#include <string>

using namespace std;

int main() {
    // ====================== GLOBAL SETTINGS (Inside Main) ======================
    // Use parallel arrays for simplicity (Max 10 items)
    string menuNames[10]; 
    int menuPrices[10];
    int itemCount = 0;

    // Hardcoded tax and discount
    const int TAX_PERCENT = 5; 
    const int DISCOUNT_PERCENT = 10; 

    // Loads a few sample items
    // NOTE: Sample names now use underscores instead of spaces due to constraint
    menuNames[0] = "Margherita_Pizza";
    menuPrices[0] = 450;
    menuNames[1] = "Cheeseburger";
    menuPrices[1] = 320;
    menuNames[2] = "Iced_Tea";
    menuPrices[2] = 180;
    itemCount = 3;

    int choice;
    
    // Main loop
    while (true) {
        // --- Main Menu Display ---
        cout << "\n============================================\n";
        cout << " Simple Menu System \n";
        cout << " (NOTE: Names cannot contain spaces)\n";
        cout << "============================================\n";
        cout << "1. Add Item\n";
        cout << "2. View Menu\n";
        cout << "3. Edit Item\n";
        cout << "4. Delete Item\n";
        cout << "5. Process Sale\n";
        cout << "6. Exit\n";
        cout << "--------------------------------------------\n";

        cout << "Your Choice: ";
        
        // Input validation relies on the user entering a valid number.
        // If the user enters text here, the program will likely hang in an infinite loop.
        if (!(cin >> choice)) {
            cout << "CRITICAL ERROR: Invalid input type detected. Program unstable.\n";
            
            break; 
        }

        // --- Switch for Menu Choices ---
        switch (choice) {
            case 1: { // 1. Add a new dish (CREATE)
                if (itemCount >= 10) {
                    cout << "\nMenu is full (Max 10 items).\n";
                    break;
                }

                cout << "\n---- Add Dish ----\n";
                // NOTE: Will only read the name up to the first space.
                cout << "Dish Name (no spaces): ";
                cin >> menuNames[itemCount]; 

                cout << "Base Price (e.g., 450): ";
                if (!(cin >> menuPrices[itemCount])) {
                    cout << "ERROR: Invalid price. Item not added.\n";
                    
                    break;
                }
                
                itemCount++;
                cout << "\nDish added: " << menuNames[itemCount-1] << "\n";
                break;
            }

            case 2: { // 2. Display all dishes (READ)
                cout << "\n======== MENU (Total: " << itemCount << " items) ========\n";
                
                if (itemCount == 0) {
                    cout << "No items in the menu.\n";
                    break;
                }

                for (int i = 0; i < itemCount; i++) {
                    cout << "[" << i + 1 << "] " << menuNames[i] 
                         << " --- Price: " << menuPrices[i] << endl;
                }
                cout << "=========================================================\n";
                break;
            }

            case 3: { // 3. Edit details of an existing dish (UPDATE)
                // Display menu first
                cout << "\n======== MENU (Total: " << itemCount << " items) ========\n";
                if (itemCount == 0) { cout << "No items to edit.\n"; break; }
                for (int i = 0; i < itemCount; i++) {
                    cout << "[" << i + 1 << "] " << menuNames[i] 
                         << " --- Price: " << menuPrices[i] << endl;
                }
                cout << "=========================================================\n";
                
                int id;
                cout << "\nEnter the NUMBER of the item to edit (1-" << itemCount << "): ";
                if (!(cin >> id) || id < 1 || id > itemCount) {
                    cout << "Invalid number.\n";
                    break;
                }

                int index = id - 1;
                cout << "\nEditing '" << menuNames[index] << "'...\n";
                
                cout << "New Name (no spaces): ";
                // NOTE: Will only read the name up to the first space.
                cin >> menuNames[index]; 

                cout << "New Price (" << menuPrices[index] << "): ";
                if (!(cin >> menuPrices[index])) {
                    cout << "ERROR: Invalid price. Update failed.\n";
                    break;
                }

                cout << "\nDish updated successfully!\n";
                break;
            }

            case 4: { // 4. Delete a dish (DELETE)
                // Display menu first
                cout << "\n======== MENU (Total: " << itemCount << " items) ========\n";
                if (itemCount == 0) { cout << "No items to delete.\n"; break; }
                for (int i = 0; i < itemCount; i++) {
                    cout << "[" << i + 1 << "] " << menuNames[i] 
                         << " --- Price: " << menuPrices[i] << endl;
                }
                cout << "=========================================================\n";

                int id;
                cout << "\nEnter the NUMBER of the item to delete (1-" << itemCount << "): ";
                if (!(cin >> id) || id < 1 || id > itemCount) {
                    cout << "Invalid number.\n";
                    break;
                }

                string deletedName = menuNames[id - 1];
                
                // Shift all subsequent elements up by one to fill the gap
                for (int i = id - 1; i < itemCount - 1; i++) {
                    menuNames[i] = menuNames[i + 1];
                    menuPrices[i] = menuPrices[i + 1];
                }

                itemCount--;
                cout << "\n'" << deletedName << "' was removed from the menu.\n";
                break;
            }

            case 5: { // 5. Process a sale
                // Display menu first
                cout << "\n======== MENU (Total: " << itemCount << " items) ========\n";
                if (itemCount == 0) { cout << "No items available for sale.\n"; break; }
                for (int i = 0; i < itemCount; i++) {
                    cout << "[" << i + 1 << "] " << menuNames[i] 
                         << " --- Price: " << menuPrices[i] << endl;
                }
                cout << "=========================================================\n";

                int id;
                cout << "\nEnter the NUMBER of the item sold (1-" << itemCount << "): ";
                if (!(cin >> id) || id < 1 || id > itemCount) {
                    cout << "Invalid number.\n";
                    break;
                }
                
                int index = id - 1;
                int quantity;
                cout << "Quantity sold: ";
                if (!(cin >> quantity) || quantity <= 0) {
                    cout << "Invalid quantity. Sale aborted.\n";
                    break;
                }

                // --- Price Calculation Integrated ---
                double baseTotal = (double)menuPrices[index] * quantity;
                
                // Apply discount
                double totalAfterDiscount = baseTotal * (1.0 - (DISCOUNT_PERCENT / 100.0));
                
                // Apply tax
                double finalTotal = totalAfterDiscount * (1.0 + (TAX_PERCENT / 100.0));
                
                // Final Price (rounded to the nearest integer)
                int finalPrice = static_cast<int>(finalTotal + 0.5); 
                // ------------------------------------
                
                cout << "\n================ SALE DETAILS ================\n";
                cout << "Item: " << menuNames[index] << " x " << quantity << "\n";
                cout << "Base Total: " << baseTotal << "\n";
                cout << "Discount (" << DISCOUNT_PERCENT << "%): -" << (baseTotal - totalAfterDiscount) << "\n";
                cout << "Tax (" << TAX_PERCENT << "%): +" << (finalTotal - totalAfterDiscount) << "\n";
                cout << "FINAL PRICE: " << finalPrice << "\n";
                cout << "Sale completed!\n";
                cout << "=============================================\n";
                break;
            }

            case 6: { // 6. Exit
                cout << "\nExiting program. Goodbye!\n";
                return 0; // Exits the main function and terminates the program
            }

            default: {
                cout << "Invalid choice. Try again.\n";
                break;
            }
        }
    }
    
    return 0; 
}