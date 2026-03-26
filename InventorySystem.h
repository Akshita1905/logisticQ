#ifndef INVENTORY_SYSTEM_H
#define INVENTORY_SYSTEM_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <map>

// Forward declarations
class Product;
class Supplier;
class Transaction;
class Category;
class User;
class Order;
class Invoice;

// Base class for all entities
class Entity {
protected:
    int id;
    std::string name;
public:
    Entity(int id, const std::string& name) : id(id), name(name) {}
    virtual ~Entity() = default;
    
    int getId() const { return id; }
    std::string getName() const { return name; }
};

// Category class
class Category : public Entity {
private:
    std::string description;
    std::vector<std::shared_ptr<Product>> products;

public:
    Category(int id, const std::string& name, const std::string& description);
    void addProduct(std::shared_ptr<Product> product);
    void removeProduct(int productId);
    std::vector<std::shared_ptr<Product>> getProducts() const;
    std::string getDescription() const { return description; }
};

// Product class
class Product : public Entity {
private:
    std::string sku;
    double price;
    int quantity;
    int reorderLevel;
    int reorderQuantity;
    std::shared_ptr<Category> category;
    std::shared_ptr<Supplier> supplier;
    std::tm expirationDate;
    bool isPerishable;

public:
    Product(int id, const std::string& name, const std::string& sku,
            double price, int quantity, int reorderLevel, int reorderQuantity,
            std::shared_ptr<Category> category, std::shared_ptr<Supplier> supplier,
            const std::tm& expirationDate, bool isPerishable);
    
    void updateStock(int quantity);
    bool isLowStock() const;
    bool isExpired() const;
    std::string getProductDetails() const;
    
    // Getters
    std::string getSku() const { return sku; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    int getReorderLevel() const { return reorderLevel; }
    int getReorderQuantity() const { return reorderQuantity; }
    std::shared_ptr<Category> getCategory() const { return category; }
    std::shared_ptr<Supplier> getSupplier() const { return supplier; }
    std::tm getExpirationDate() const { return expirationDate; }
    bool getIsPerishable() const { return isPerishable; }
};

// Supplier class
class Supplier : public Entity {
private:
    std::string contactPerson;
    std::string phone;
    std::string email;
    std::string address;
    double rating;
    int deliveryLeadTime; // in days
    std::vector<std::shared_ptr<Product>> suppliedProducts;

public:
    Supplier(int id, const std::string& name, const std::string& contactPerson,
             const std::string& phone, const std::string& email,
             const std::string& address);
    
    void addProduct(std::shared_ptr<Product> product);
    void removeProduct(int productId);
    void updateRating(double newRating);
    void updateLeadTime(int days);
    std::string getSupplierDetails() const;
    
    // Getters
    std::string getContactPerson() const { return contactPerson; }
    std::string getPhone() const { return phone; }
    std::string getEmail() const { return email; }
    std::string getAddress() const { return address; }
    double getRating() const { return rating; }
    int getDeliveryLeadTime() const { return deliveryLeadTime; }
};

// Transaction class
class Transaction : public Entity {
private:
    std::tm transactionDate;
    std::string type; // "PURCHASE" or "SALE"
    std::map<std::shared_ptr<Product>, int> items; // product and quantity
    double totalAmount;
    std::shared_ptr<Supplier> supplier; // for purchases
    std::string customerName; // for sales

public:
    Transaction(int id, const std::string& type,
                const std::map<std::shared_ptr<Product>, int>& items,
                std::shared_ptr<Supplier> supplier = nullptr,
                const std::string& customerName = "");
    
    void addItem(std::shared_ptr<Product> product, int quantity);
    void removeItem(std::shared_ptr<Product> product);
    double calculateTotal();
    std::string getTransactionDetails() const;
};

// User class
class User : public Entity {
private:
    std::string username;
    std::string password;
    std::string role; // "ADMIN" or "STAFF"
    bool isActive;

public:
    User(int id, const std::string& name, const std::string& username,
         const std::string& password, const std::string& role);
    
    bool authenticate(const std::string& password) const;
    bool hasPermission(const std::string& action) const;
    void deactivate();
    void activate();
    
    // Getters
    std::string getUsername() const { return username; }
    std::string getRole() const { return role; }
    bool getIsActive() const { return isActive; }
};

// Inventory System class
class InventorySystem {
private:
    std::vector<std::shared_ptr<Product>> products;
    std::vector<std::shared_ptr<Supplier>> suppliers;
    std::vector<std::shared_ptr<Category>> categories;
    std::vector<std::shared_ptr<Transaction>> transactions;
    std::vector<std::shared_ptr<User>> users;
    std::shared_ptr<User> currentUser;
    
    int nextProductId;
    int nextSupplierId;
    int nextCategoryId;
    int nextTransactionId;
    int nextUserId;

public:
    InventorySystem();
    
    // Authentication
    bool login(const std::string& username, const std::string& password);
    void logout();
    
    // Product management
    std::shared_ptr<Product> addProduct(const std::string& name, const std::string& sku,
                                      double price, int quantity, int reorderLevel,
                                      int reorderQuantity, int categoryId, int supplierId,
                                      const std::tm& expirationDate, bool isPerishable);
    bool updateProduct(int productId, const std::string& name, double price,
                      int reorderLevel, int reorderQuantity);
    bool deleteProduct(int productId);
    
    // Supplier management
    std::shared_ptr<Supplier> addSupplier(const std::string& name,
                                        const std::string& contactPerson,
                                        const std::string& phone,
                                        const std::string& email,
                                        const std::string& address);
    bool updateSupplier(int supplierId, const std::string& name,
                       const std::string& contactPerson, const std::string& phone,
                       const std::string& email, const std::string& address);
    bool deleteSupplier(int supplierId);
    
    // Category management
    std::shared_ptr<Category> addCategory(const std::string& name,
                                        const std::string& description);
    bool updateCategory(int categoryId, const std::string& name,
                       const std::string& description);
    bool deleteCategory(int categoryId);
    
    // Transaction management
    std::shared_ptr<Transaction> createTransaction(const std::string& type,
                                                 const std::map<std::shared_ptr<Product>, int>& items,
                                                 std::shared_ptr<Supplier> supplier = nullptr,
                                                 const std::string& customerName = "");
    
    // Stock management
    bool updateStock(int productId, int quantity);
    std::vector<std::shared_ptr<Product>> getLowStockProducts() const;
    
    // Reporting
    std::vector<std::shared_ptr<Transaction>> getTransactionsByDate(const std::tm& startDate,
                                                                  const std::tm& endDate) const;
    std::vector<std::shared_ptr<Transaction>> getTransactionsByProduct(int productId) const;
    std::vector<std::shared_ptr<Transaction>> getTransactionsBySupplier(int supplierId) const;
    
    // User management
    std::shared_ptr<User> addUser(const std::string& name, const std::string& username,
                                 const std::string& password, const std::string& role);
    bool updateUser(int userId, const std::string& name, const std::string& role);
    bool deleteUser(int userId);
};

#endif // INVENTORY_SYSTEM_H 