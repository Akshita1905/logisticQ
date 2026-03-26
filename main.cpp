#include "InventorySystem.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

void printMenu() {
    std::cout << "\n=== Inventory Management System ===\n"
              << "1. Product Management\n"
              << "2. Supplier Management\n"
              << "3. Stock Management\n"
              << "4. Transaction Management\n"
              << "5. Reports\n"
              << "6. User Management\n"
              << "7. Exit\n"
              << "Enter your choice: ";
}

void printProductMenu() {
    std::cout << "\n=== Product Management ===\n"
              << "1. Add new product\n"
              << "2. Update product\n"
              << "3. Delete product\n"
              << "4. View product details\n"
              << "5. Back to main menu\n"
              << "Enter your choice: ";
}

void printSupplierMenu() {
    std::cout << "\n=== Supplier Management ===\n"
              << "1. Add new supplier\n"
              << "2. Update supplier\n"
              << "3. Delete supplier\n"
              << "4. View supplier details\n"
              << "5. Back to main menu\n"
              << "Enter your choice: ";
}

void printStockMenu() {
    std::cout << "\n=== Stock Management ===\n"
              << "1. Update stock\n"
              << "2. View low stock items\n"
              << "3. View stock levels\n"
              << "4. Back to main menu\n"
              << "Enter your choice: ";
}

void printTransactionMenu() {
    std::cout << "\n=== Transaction Management ===\n"
              << "1. New purchase\n"
              << "2. New sale\n"
              << "3. View transaction history\n"
              << "4. Back to main menu\n"
              << "Enter your choice: ";
}

void printReportMenu() {
    std::cout << "\n=== Reports ===\n"
              << "1. Sales report\n"
              << "2. Purchase report\n"
              << "3. Low stock report\n"
              << "4. Supplier performance report\n"
              << "5. Back to main menu\n"
              << "Enter your choice: ";
}

std::tm getDate() {
    std::tm date;
    std::cout << "Enter year (YYYY): ";
    std::cin >> date.tm_year;
    date.tm_year -= 1900;
    
    std::cout << "Enter month (1-12): ";
    std::cin >> date.tm_mon;
    date.tm_mon -= 1;
    
    std::cout << "Enter day (1-31): ";
    std::cin >> date.tm_mday;
    
    date.tm_hour = 0;
    date.tm_min = 0;
    date.tm_sec = 0;
    date.tm_isdst = -1;
    
    return date;
}

void handleProductManagement(InventorySystem& system) {
    int choice;
    while (true) {
        printProductMenu();
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: {  // Add new product
                std::string name, sku;
                double price;
                int quantity, reorderLevel, reorderQuantity;
                int categoryId, supplierId;
                bool isPerishable;
                
                std::cout << "Enter product name: ";
                std::getline(std::cin, name);
                
                std::cout << "Enter SKU: ";
                std::getline(std::cin, sku);
                
                std::cout << "Enter price: ";
                std::cin >> price;
                
                std::cout << "Enter initial quantity: ";
                std::cin >> quantity;
                
                std::cout << "Enter reorder level: ";
                std::cin >> reorderLevel;
                
                std::cout << "Enter reorder quantity: ";
                std::cin >> reorderQuantity;
                
                std::cout << "Enter category ID: ";
                std::cin >> categoryId;
                
                std::cout << "Enter supplier ID: ";
                std::cin >> supplierId;
                
                std::cout << "Is product perishable? (1 for yes, 0 for no): ";
                std::cin >> isPerishable;
                
                std::tm expirationDate;
                if (isPerishable) {
                    std::cout << "Enter expiration date:\n";
                    expirationDate = getDate();
                } else {
                    expirationDate = std::tm();
                }
                
                auto product = system.addProduct(name, sku, price, quantity,
                                               reorderLevel, reorderQuantity,
                                               categoryId, supplierId,
                                               expirationDate, isPerishable);
                
                if (product) {
                    std::cout << "Product added successfully!\n";
                } else {
                    std::cout << "Failed to add product.\n";
                }
                break;
            }
            
            case 2: {  // Update product
                int productId;
                std::string name;
                double price;
                int reorderLevel, reorderQuantity;
                
                std::cout << "Enter product ID: ";
                std::cin >> productId;
                std::cin.ignore();
                
                std::cout << "Enter new name: ";
                std::getline(std::cin, name);
                
                std::cout << "Enter new price: ";
                std::cin >> price;
                
                std::cout << "Enter new reorder level: ";
                std::cin >> reorderLevel;
                
                std::cout << "Enter new reorder quantity: ";
                std::cin >> reorderQuantity;
                
                if (system.updateProduct(productId, name, price,
                                       reorderLevel, reorderQuantity)) {
                    std::cout << "Product updated successfully!\n";
                } else {
                    std::cout << "Failed to update product.\n";
                }
                break;
            }
            
            case 3: {  // Delete product
                int productId;
                
                std::cout << "Enter product ID: ";
                std::cin >> productId;
                
                if (system.deleteProduct(productId)) {
                    std::cout << "Product deleted successfully!\n";
                } else {
                    std::cout << "Failed to delete product.\n";
                }
                break;
            }
            
            case 4: {  // View product details
                int productId;
                
                std::cout << "Enter product ID: ";
                std::cin >> productId;
                
                // Implementation needed
                break;
            }
            
            case 5:  // Back to main menu
                return;
            
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }
}

void handleSupplierManagement(InventorySystem& system) {
    int choice;
    while (true) {
        printSupplierMenu();
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: {  // Add new supplier
                std::string name, contactPerson, phone, email, address;
                
                std::cout << "Enter supplier name: ";
                std::getline(std::cin, name);
                
                std::cout << "Enter contact person: ";
                std::getline(std::cin, contactPerson);
                
                std::cout << "Enter phone number: ";
                std::getline(std::cin, phone);
                
                std::cout << "Enter email: ";
                std::getline(std::cin, email);
                
                std::cout << "Enter address: ";
                std::getline(std::cin, address);
                
                auto supplier = system.addSupplier(name, contactPerson,
                                                 phone, email, address);
                
                if (supplier) {
                    std::cout << "Supplier added successfully!\n";
                } else {
                    std::cout << "Failed to add supplier.\n";
                }
                break;
            }
            
            case 2: {  // Update supplier
                // Implementation needed
                break;
            }
            
            case 3: {  // Delete supplier
                // Implementation needed
                break;
            }
            
            case 4: {  // View supplier details
                // Implementation needed
                break;
            }
            
            case 5:  // Back to main menu
                return;
            
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }
}

void handleStockManagement(InventorySystem& system) {
    int choice;
    while (true) {
        printStockMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1: {  // Update stock
                int productId, quantity;
                
                std::cout << "Enter product ID: ";
                std::cin >> productId;
                
                std::cout << "Enter quantity change (positive for addition, negative for reduction): ";
                std::cin >> quantity;
                
                if (system.updateStock(productId, quantity)) {
                    std::cout << "Stock updated successfully!\n";
                } else {
                    std::cout << "Failed to update stock.\n";
                }
                break;
            }
            
            case 2: {  // View low stock items
                auto lowStockProducts = system.getLowStockProducts();
                
                if (lowStockProducts.empty()) {
                    std::cout << "No low stock items found.\n";
                } else {
                    std::cout << "Low stock items:\n";
                    for (const auto& product : lowStockProducts) {
                        std::cout << product->getProductDetails() << "\n\n";
                    }
                }
                break;
            }
            
            case 3: {  // View stock levels
                // Implementation needed
                break;
            }
            
            case 4:  // Back to main menu
                return;
            
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }
}

int main() {
    InventorySystem system;
    int choice;
    
    // Add default admin user
    system.addUser("Admin", "admin", "admin123", "ADMIN");
    
    while (true) {
        std::cout << "\n=== Login / Signup ===\n"
                  << "1. Login\n"
                  << "2. Signup\n"
                  << "3. Exit\n"
                  << "Enter your choice: ";
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: {  // Login
                std::string username, password;
                std::cout << "Username: ";
                std::getline(std::cin, username);
                std::cout << "Password: ";
                std::getline(std::cin, password);
                
                if (!system.login(username, password)) {
                    std::cout << "Invalid credentials. Please try again.\n";
                    continue;
                }
                
                while (true) {
                    printMenu();
                    std::cin >> choice;
                    std::cin.ignore();
                    
                    switch (choice) {
                        case 1:  // Product Management
                            handleProductManagement(system);
                            break;
                        
                        case 2:  // Supplier Management
                            handleSupplierManagement(system);
                            break;
                        
                        case 3:  // Stock Management
                            handleStockManagement(system);
                            break;
                        
                        case 4:  // Transaction Management
                            // Implementation needed
                            break;
                        
                        case 5:  // Reports
                            // Implementation needed
                            break;
                        
                        case 6:  // User Management
                            // Implementation needed
                            break;
                        
                        case 7:  // Exit
                            std::cout << "Thank you for using the Inventory Management System!\n";
                            return 0;
                        
                        default:
                            std::cout << "Invalid choice. Please try again.\n";
                    }
                }
            }
            
            case 2: {  // Signup
                std::string name, username, password, role;
                std::cout << "Enter your name: ";
                std::getline(std::cin, name);
                std::cout << "Enter desired username: ";
                std::getline(std::cin, username);
                std::cout << "Enter password: ";
                std::getline(std::cin, password);
                std::cout << "Enter role (ADMIN/STAFF): ";
                std::getline(std::cin, role);
                
                auto user = system.addUser(name, username, password, role);
                if (user) {
                    std::cout << "Signup successful! You can now login.\n";
                } else {
                    std::cout << "Signup failed. Username may already exist.\n";
                }
                break;
            }
            
            case 3:  // Exit
                std::cout << "Thank you for using the Inventory Management System!\n";
                return 0;
            
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }
    
    return 0;
} 