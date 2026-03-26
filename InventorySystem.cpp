#include "InventorySystem.h"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>

// Category implementation
Category::Category(int id, const std::string& name, const std::string& description)
    : Entity(id, name), description(description) {}

void Category::addProduct(std::shared_ptr<Product> product) {
    products.push_back(product);
}

void Category::removeProduct(int productId) {
    products.erase(
        std::remove_if(products.begin(), products.end(),
                      [productId](const auto& product) {
                          return product->getId() == productId;
                      }),
        products.end());
}

std::vector<std::shared_ptr<Product>> Category::getProducts() const {
    return products;
}

// Product implementation
Product::Product(int id, const std::string& name, const std::string& sku,
                double price, int quantity, int reorderLevel, int reorderQuantity,
                std::shared_ptr<Category> category, std::shared_ptr<Supplier> supplier,
                const std::tm& expirationDate, bool isPerishable)
    : Entity(id, name), sku(sku), price(price), quantity(quantity),
      reorderLevel(reorderLevel), reorderQuantity(reorderQuantity),
      category(category), supplier(supplier),
      expirationDate(expirationDate), isPerishable(isPerishable) {}

void Product::updateStock(int quantity) {
    this->quantity += quantity;
}

bool Product::isLowStock() const {
    return quantity <= reorderLevel;
}

bool Product::isExpired() const {
    if (!isPerishable) return false;
    
    time_t now = time(nullptr);
    std::tm currentTime = *localtime(&now);
    std::tm expDate = expirationDate;
    time_t expTime = mktime(&expDate);
    time_t currTime = mktime(&currentTime);
    return expTime < currTime;
}

std::string Product::getProductDetails() const {
    std::stringstream ss;
    ss << "Product: " << name << "\n"
       << "SKU: " << sku << "\n"
       << "Price: $" << std::fixed << std::setprecision(2) << price << "\n"
       << "Quantity: " << quantity << "\n"
       << "Category: " << category->getName() << "\n"
       << "Supplier: " << supplier->getName() << "\n"
       << "Status: " << (isLowStock() ? "Low Stock" : "In Stock");
    
    if (isPerishable) {
        ss << "\nExpiration Date: " << std::put_time(&expirationDate, "%Y-%m-%d");
    }
    
    return ss.str();
}

// Supplier implementation
Supplier::Supplier(int id, const std::string& name, const std::string& contactPerson,
                  const std::string& phone, const std::string& email,
                  const std::string& address)
    : Entity(id, name), contactPerson(contactPerson), phone(phone),
      email(email), address(address), rating(0.0), deliveryLeadTime(0) {}

void Supplier::addProduct(std::shared_ptr<Product> product) {
    suppliedProducts.push_back(product);
}

void Supplier::removeProduct(int productId) {
    suppliedProducts.erase(
        std::remove_if(suppliedProducts.begin(), suppliedProducts.end(),
                      [productId](const auto& product) {
                          return product->getId() == productId;
                      }),
        suppliedProducts.end());
}

void Supplier::updateRating(double newRating) {
    rating = newRating;
}

void Supplier::updateLeadTime(int days) {
    deliveryLeadTime = days;
}

std::string Supplier::getSupplierDetails() const {
    std::stringstream ss;
    ss << "Supplier: " << name << "\n"
       << "Contact Person: " << contactPerson << "\n"
       << "Phone: " << phone << "\n"
       << "Email: " << email << "\n"
       << "Address: " << address << "\n"
       << "Rating: " << std::fixed << std::setprecision(1) << rating << "/5.0\n"
       << "Delivery Lead Time: " << deliveryLeadTime << " days";
    return ss.str();
}

// Transaction implementation
Transaction::Transaction(int id, const std::string& type,
                        const std::map<std::shared_ptr<Product>, int>& items,
                        std::shared_ptr<Supplier> supplier,
                        const std::string& customerName)
    : Entity(id, "Transaction " + std::to_string(id)), type(type),
      items(items), supplier(supplier), customerName(customerName) {
    time_t now = time(nullptr);
    transactionDate = *localtime(&now);
    totalAmount = calculateTotal();
}

void Transaction::addItem(std::shared_ptr<Product> product, int quantity) {
    items[product] = quantity;
    totalAmount = calculateTotal();
}

void Transaction::removeItem(std::shared_ptr<Product> product) {
    items.erase(product);
    totalAmount = calculateTotal();
}

double Transaction::calculateTotal() {
    double total = 0.0;
    for (const auto& [product, quantity] : items) {
        total += product->getPrice() * quantity;
    }
    return total;
}

std::string Transaction::getTransactionDetails() const {
    std::stringstream ss;
    ss << "Transaction ID: " << id << "\n"
       << "Type: " << type << "\n"
       << "Date: " << std::put_time(&transactionDate, "%Y-%m-%d %H:%M:%S") << "\n"
       << "Items:\n";
    
    for (const auto& [product, quantity] : items) {
        ss << "- " << product->getName() << " x " << quantity
           << " @ $" << std::fixed << std::setprecision(2) << product->getPrice()
           << " = $" << (product->getPrice() * quantity) << "\n";
    }
    
    ss << "Total Amount: $" << std::fixed << std::setprecision(2) << totalAmount << "\n";
    
    if (type == "PURCHASE" && supplier) {
        ss << "Supplier: " << supplier->getName();
    } else if (type == "SALE") {
        ss << "Customer: " << customerName;
    }
    
    return ss.str();
}

// User implementation
User::User(int id, const std::string& name, const std::string& username,
           const std::string& password, const std::string& role)
    : Entity(id, name), username(username), password(password),
      role(role), isActive(true) {}

bool User::authenticate(const std::string& password) const {
    return this->password == password && isActive;
}

bool User::hasPermission(const std::string& action) const {
    if (!isActive) return false;
    
    if (role == "ADMIN") return true;
    
    // Staff permissions
    if (action == "view" || action == "add" || action == "update") return true;
    if (action == "delete") return false;
    
    return false;
}

void User::deactivate() {
    isActive = false;
}

void User::activate() {
    isActive = true;
}

// InventorySystem implementation
InventorySystem::InventorySystem()
    : nextProductId(1), nextSupplierId(1), nextCategoryId(1),
      nextTransactionId(1), nextUserId(1) {}

bool InventorySystem::login(const std::string& username, const std::string& password) {
    auto user = std::find_if(users.begin(), users.end(),
                            [&username](const auto& u) {
                                return u->getUsername() == username;
                            });
    
    if (user != users.end() && (*user)->authenticate(password)) {
        currentUser = *user;
        return true;
    }
    return false;
}

void InventorySystem::logout() {
    currentUser = nullptr;
}

std::shared_ptr<Product> InventorySystem::addProduct(
    const std::string& name, const std::string& sku,
    double price, int quantity, int reorderLevel,
    int reorderQuantity, int categoryId, int supplierId,
    const std::tm& expirationDate, bool isPerishable) {
    
    auto category = std::find_if(categories.begin(), categories.end(),
                                [categoryId](const auto& c) {
                                    return c->getId() == categoryId;
                                });
    
    auto supplier = std::find_if(suppliers.begin(), suppliers.end(),
                                [supplierId](const auto& s) {
                                    return s->getId() == supplierId;
                                });
    
    if (category != categories.end() && supplier != suppliers.end()) {
        auto product = std::make_shared<Product>(
            nextProductId++, name, sku, price, quantity,
            reorderLevel, reorderQuantity, *category, *supplier,
            expirationDate, isPerishable);
        
        (*category)->addProduct(product);
        (*supplier)->addProduct(product);
        products.push_back(product);
        return product;
    }
    return nullptr;
}

bool InventorySystem::updateProduct(int productId, const std::string& name,
                                  double price, int reorderLevel,
                                  int reorderQuantity) {
    auto product = std::find_if(products.begin(), products.end(),
                               [productId](const auto& p) {
                                   return p->getId() == productId;
                               });
    
    if (product != products.end()) {
        // Update product details
        return true;
    }
    return false;
}

bool InventorySystem::deleteProduct(int productId) {
    auto product = std::find_if(products.begin(), products.end(),
                               [productId](const auto& p) {
                                   return p->getId() == productId;
                               });
    
    if (product != products.end()) {
        auto category = (*product)->getCategory();
        auto supplier = (*product)->getSupplier();
        
        category->removeProduct(productId);
        supplier->removeProduct(productId);
        products.erase(product);
        return true;
    }
    return false;
}

std::shared_ptr<Supplier> InventorySystem::addSupplier(
    const std::string& name, const std::string& contactPerson,
    const std::string& phone, const std::string& email,
    const std::string& address) {
    
    auto supplier = std::make_shared<Supplier>(
        nextSupplierId++, name, contactPerson, phone, email, address);
    suppliers.push_back(supplier);
    return supplier;
}

bool InventorySystem::updateStock(int productId, int quantity) {
    auto product = std::find_if(products.begin(), products.end(),
                               [productId](const auto& p) {
                                   return p->getId() == productId;
                               });
    
    if (product != products.end()) {
        (*product)->updateStock(quantity);
        return true;
    }
    return false;
}

std::vector<std::shared_ptr<Product>> InventorySystem::getLowStockProducts() const {
    std::vector<std::shared_ptr<Product>> lowStockProducts;
    for (const auto& product : products) {
        if (product->isLowStock()) {
            lowStockProducts.push_back(product);
        }
    }
    return lowStockProducts;
}

std::vector<std::shared_ptr<Transaction>> InventorySystem::getTransactionsByDate(
    const std::tm& startDate, const std::tm& endDate) const {
    
    std::vector<std::shared_ptr<Transaction>> result;
    for (const auto& transaction : transactions) {
        // Compare dates and add to result if within range
    }
    return result;
}

std::shared_ptr<User> InventorySystem::addUser(const std::string& name, const std::string& username,
                                 const std::string& password, const std::string& role) {
    // Check for unique username
    auto it = std::find_if(users.begin(), users.end(), [&username](const std::shared_ptr<User>& user) {
        return user->getUsername() == username;
    });
    if (it != users.end()) {
        return nullptr; // Username already exists
    }
    auto user = std::make_shared<User>(nextUserId++, name, username, password, role);
    users.push_back(user);
    return user;
} 