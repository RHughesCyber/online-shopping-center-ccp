#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <iomanip>
#include <limits>

using namespace std;

// Global mutex used to protect shared product stock during checkout and multithreading.
mutex catalogMutex;

// Product class stores product details and provides public methods for interaction.
class Product {
private:
    int id;
    string name;
    string description;
    double price;
    int stockQuantity;

public:
    Product(int productId, string productName, string productDescription, double productPrice, int stock)
        : id(productId), name(productName), description(productDescription), price(productPrice), stockQuantity(stock) {}

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    string getDescription() const {
        return description;
    }

    double getPrice() const {
        return price;
    }

    int getStockQuantity() const {
        return stockQuantity;
    }

    void updateProduct(string newName, string newDescription, double newPrice, int newStock) {
        name = newName;
        description = newDescription;
        price = newPrice;
        stockQuantity = newStock;
    }

    bool reduceStock(int quantity) {
        if (quantity <= stockQuantity) {
            stockQuantity -= quantity;
            return true;
        }
        return false;
    }

    void addStock(int quantity) {
        stockQuantity += quantity;
    }

    void displayProduct() const {
        cout << fixed << setprecision(2);
        cout << "Product ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Description: " << description << endl;
        cout << "Price: $" << price << endl;
        cout << "Stock Quantity: " << stockQuantity << endl;
        cout << "----------------------------------------" << endl;
    }
};

// CartItem stores the product ID and quantity selected by the user.
struct CartItem {
    int productId;
    int quantity;
};

// ShoppingCart class manages items and quantities.
class ShoppingCart {
private:
    vector<CartItem> items;

public:
    void addProduct(int productId, int quantity) {
        for (int i = 0; i < items.size(); i++) {
            if (items[i].productId == productId) {
                items[i].quantity += quantity;
                return;
            }
        }

        CartItem newItem;
        newItem.productId = productId;
        newItem.quantity = quantity;
        items.push_back(newItem);
    }

    bool removeProduct(int productId) {
        for (int i = 0; i < items.size(); i++) {
            if (items[i].productId == productId) {
                items.erase(items.begin() + i);
                return true;
            }
        }
        return false;
    }

    bool updateQuantity(int productId, int newQuantity) {
        for (int i = 0; i < items.size(); i++) {
            if (items[i].productId == productId) {
                if (newQuantity <= 0) {
                    items.erase(items.begin() + i);
                } else {
                    items[i].quantity = newQuantity;
                }
                return true;
            }
        }
        return false;
    }

    vector<CartItem> getItems() const {
        return items;
    }

    bool isEmpty() const {
        return items.empty();
    }

    void clearCart() {
        items.clear();
    }
};

// User base class stores user information and shopping cart.
class User {
protected:
    string name;
    string email;
    string shippingAddress;
    ShoppingCart cart;

public:
    User(string userName, string userEmail, string userAddress)
        : name(userName), email(userEmail), shippingAddress(userAddress) {}

    virtual string getUserType() const {
        return "User";
    }

    virtual double getDiscountRate() const {
        return 0.0;
    }

    string getName() const {
        return name;
    }

    string getEmail() const {
        return email;
    }

    string getShippingAddress() const {
        return shippingAddress;
    }

    ShoppingCart& getCart() {
        return cart;
    }

    virtual ~User() {}
};

// Regular user receives no discount.
class RegularUser : public User {
public:
    RegularUser(string userName, string userEmail, string userAddress)
        : User(userName, userEmail, userAddress) {}

    string getUserType() const override {
        return "Regular User";
    }

    double getDiscountRate() const override {
        return 0.0;
    }
};

// Premium user receives a 10% discount.
class PremiumUser : public User {
public:
    PremiumUser(string userName, string userEmail, string userAddress)
        : User(userName, userEmail, userAddress) {}

    string getUserType() const override {
        return "Premium User";
    }

    double getDiscountRate() const override {
        return 0.10;
    }
};

// VIP user receives a 20% discount.
class VIPUser : public User {
public:
    VIPUser(string userName, string userEmail, string userAddress)
        : User(userName, userEmail, userAddress) {}

    string getUserType() const override {
        return "VIP User";
    }

    double getDiscountRate() const override {
        return 0.20;
    }
};

// Clears invalid input from the console.
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Gets a valid integer from the user.
int getValidInteger(string prompt) {
    int value;

    while (true) {
        cout << prompt;
        cin >> value;

        if (!cin.fail()) {
            clearInput();
            return value;
        }

        cout << "Invalid input. Please enter a whole number." << endl;
        clearInput();
    }
}

// Gets a valid positive integer from the user.
int getValidPositiveInteger(string prompt) {
    int value;

    while (true) {
        value = getValidInteger(prompt);

        if (value > 0) {
            return value;
        }

        cout << "Please enter a number greater than zero." << endl;
    }
}

// Gets a valid double from the user.
double getValidDouble(string prompt) {
    double value;

    while (true) {
        cout << prompt;
        cin >> value;

        if (!cin.fail() && value >= 0) {
            clearInput();
            return value;
        }

        cout << "Invalid input. Please enter a valid price." << endl;
        clearInput();
    }
}

// Finds a product in the catalog by product ID.
int findProductIndexById(const vector<Product>& catalog, int productId) {
    for (int i = 0; i < catalog.size(); i++) {
        if (catalog[i].getId() == productId) {
            return i;
        }
    }

    return -1;
}

// Displays all products in the catalog.
void displayCatalog(const vector<Product>& catalog) {
    cout << endl;
    cout << "========== PRODUCT CATALOG ==========" << endl;

    if (catalog.empty()) {
        cout << "No products are currently available." << endl;
        return;
    }

    for (int i = 0; i < catalog.size(); i++) {
        catalog[i].displayProduct();
    }
}

// Adds a new product to the catalog.
void addNewProduct(vector<Product>& catalog, int& nextProductId) {
    string name;
    string description;
    double price;
    int stock;

    cout << endl;
    cout << "========== ADD NEW PRODUCT ==========" << endl;

    cout << "Enter product name: ";
    getline(cin, name);

    cout << "Enter product description: ";
    getline(cin, description);

    price = getValidDouble("Enter product price: $");
    stock = getValidPositiveInteger("Enter stock quantity: ");

    lock_guard<mutex> lock(catalogMutex);
    catalog.push_back(Product(nextProductId, name, description, price, stock));
    nextProductId++;

    cout << "Product added successfully." << endl;
}

// Removes a product from the catalog.
void removeProductFromCatalog(vector<Product>& catalog) {
    int productId;

    displayCatalog(catalog);
    productId = getValidInteger("Enter the Product ID to remove: ");

    lock_guard<mutex> lock(catalogMutex);

    int index = findProductIndexById(catalog, productId);

    if (index == -1) {
        cout << "Product not found." << endl;
        return;
    }

    catalog.erase(catalog.begin() + index);
    cout << "Product removed successfully." << endl;
}

// Updates a product in the catalog.
void updateProductInCatalog(vector<Product>& catalog) {
    int productId;
    string name;
    string description;
    double price;
    int stock;

    displayCatalog(catalog);
    productId = getValidInteger("Enter the Product ID to update: ");

    lock_guard<mutex> lock(catalogMutex);

    int index = findProductIndexById(catalog, productId);

    if (index == -1) {
        cout << "Product not found." << endl;
        return;
    }

    cout << "Enter new product name: ";
    getline(cin, name);

    cout << "Enter new product description: ";
    getline(cin, description);

    price = getValidDouble("Enter new product price: $");
    stock = getValidPositiveInteger("Enter new stock quantity: ");

    catalog[index].updateProduct(name, description, price, stock);

    cout << "Product updated successfully." << endl;
}

// Adds an item to the user's cart.
void addItemToCart(User& user, const vector<Product>& catalog) {
    int productId;
    int quantity;

    displayCatalog(catalog);

    productId = getValidInteger("Enter Product ID to add to cart: ");
    quantity = getValidPositiveInteger("Enter quantity: ");

    int index = findProductIndexById(catalog, productId);

    if (index == -1) {
        cout << "Product not found." << endl;
        return;
    }

    if (quantity > catalog[index].getStockQuantity()) {
        cout << "Not enough stock available." << endl;
        return;
    }

    user.getCart().addProduct(productId, quantity);

    cout << "Product added to cart successfully." << endl;
}

// Removes an item from the user's cart.
void removeItemFromCart(User& user) {
    int productId;

    if (user.getCart().isEmpty()) {
        cout << "Your cart is empty." << endl;
        return;
    }

    productId = getValidInteger("Enter Product ID to remove from cart: ");

    if (user.getCart().removeProduct(productId)) {
        cout << "Product removed from cart." << endl;
    } else {
        cout << "Product was not found in your cart." << endl;
    }
}

// Updates the quantity of an item in the user's cart.
void updateCartQuantity(User& user, const vector<Product>& catalog) {
    int productId;
    int quantity;

    if (user.getCart().isEmpty()) {
        cout << "Your cart is empty." << endl;
        return;
    }

    productId = getValidInteger("Enter Product ID to update quantity: ");
    quantity = getValidPositiveInteger("Enter new quantity: ");

    int index = findProductIndexById(catalog, productId);

    if (index == -1) {
        cout << "Product not found in catalog." << endl;
        return;
    }

    if (quantity > catalog[index].getStockQuantity()) {
        cout << "Not enough stock available." << endl;
        return;
    }

    if (user.getCart().updateQuantity(productId, quantity)) {
        cout << "Cart quantity updated." << endl;
    } else {
        cout << "Product was not found in your cart." << endl;
    }
}

// Displays the user's cart and calculates totals.
double displayCart(User& user, const vector<Product>& catalog) {
    vector<CartItem> items = user.getCart().getItems();
    double subtotal = 0.0;

    cout << fixed << setprecision(2);
    cout << endl;
    cout << "========== SHOPPING CART ==========" << endl;

    if (items.empty()) {
        cout << "Your cart is empty." << endl;
        return 0.0;
    }

    for (int i = 0; i < items.size(); i++) {
        int index = findProductIndexById(catalog, items[i].productId);

        if (index != -1) {
            double itemTotal = catalog[index].getPrice() * items[i].quantity;
            subtotal += itemTotal;

            cout << "Product ID: " << catalog[index].getId() << endl;
            cout << "Name: " << catalog[index].getName() << endl;
            cout << "Quantity: " << items[i].quantity << endl;
            cout << "Price Each: $" << catalog[index].getPrice() << endl;
            cout << "Item Total: $" << itemTotal << endl;
            cout << "----------------------------------------" << endl;
        }
    }

    double discount = subtotal * user.getDiscountRate();
    double finalTotal = subtotal - discount;

    cout << "User Type: " << user.getUserType() << endl;
    cout << "Subtotal: $" << subtotal << endl;
    cout << "Discount: $" << discount << endl;
    cout << "Final Total: $" << finalTotal << endl;

    return finalTotal;
}

// Simulates checkout and updates product stock after purchase.
void checkout(User& user, vector<Product>& catalog) {
    string confirmation;

    if (user.getCart().isEmpty()) {
        cout << "Your cart is empty. Add products before checkout." << endl;
        return;
    }

    double finalTotal = displayCart(user, catalog);

    cout << endl;
    cout << "Would you like to complete this purchase? Type yes or no: ";
    getline(cin, confirmation);

    if (confirmation != "yes" && confirmation != "Yes" && confirmation != "YES") {
        cout << "Purchase canceled." << endl;
        return;
    }

    lock_guard<mutex> lock(catalogMutex);

    vector<CartItem> items = user.getCart().getItems();

    // First, validate all stock before making any changes.
    for (int i = 0; i < items.size(); i++) {
        int index = findProductIndexById(catalog, items[i].productId);

        if (index == -1) {
            cout << "Checkout failed. A product in your cart no longer exists." << endl;
            return;
        }

        if (items[i].quantity > catalog[index].getStockQuantity()) {
            cout << "Checkout failed. Not enough stock for " << catalog[index].getName() << "." << endl;
            return;
        }
    }

    // If validation passes, reduce stock quantities.
    for (int i = 0; i < items.size(); i++) {
        int index = findProductIndexById(catalog, items[i].productId);
        catalog[index].reduceStock(items[i].quantity);
    }

    cout << endl;
    cout << "========== ORDER DETAILS ==========" << endl;
    cout << "Customer Name: " << user.getName() << endl;
    cout << "Email: " << user.getEmail() << endl;
    cout << "Shipping Address: " << user.getShippingAddress() << endl;
    cout << "User Type: " << user.getUserType() << endl;
    cout << "Final Amount Paid: $" << finalTotal << endl;
    cout << "Order Status: Purchase completed successfully." << endl;

    user.getCart().clearCart();
}

// Simulates a user purchasing a product in a separate thread.
void simulatedUserPurchase(vector<Product>& catalog, int productId, int quantity, string simulatedUserName) {
    lock_guard<mutex> lock(catalogMutex);

    int index = findProductIndexById(catalog, productId);

    cout << simulatedUserName << " is attempting to purchase Product ID " << productId << "." << endl;

    if (index == -1) {
        cout << simulatedUserName << ": Product not found." << endl;
        return;
    }

    if (catalog[index].reduceStock(quantity)) {
        cout << simulatedUserName << " successfully purchased " << quantity << " unit(s) of "
             << catalog[index].getName() << "." << endl;
    } else {
        cout << simulatedUserName << " could not complete the purchase because stock was too low." << endl;
    }
}

// Runs the multithreading simulation.
void runMultithreadingSimulation(vector<Product>& catalog) {
    cout << endl;
    cout << "========== MULTITHREADING SIMULATION ==========" << endl;
    cout << "This simulation shows multiple users attempting to purchase products at the same time." << endl;
    cout << "A mutex lock protects the shared product stock from unsafe changes." << endl;
    cout << endl;

    thread userOne(simulatedUserPurchase, ref(catalog), 1, 1, "Simulated User 1");
    thread userTwo(simulatedUserPurchase, ref(catalog), 1, 2, "Simulated User 2");
    thread userThree(simulatedUserPurchase, ref(catalog), 2, 1, "Simulated User 3");

    userOne.join();
    userTwo.join();
    userThree.join();

    cout << endl;
    cout << "Simulation complete. Updated catalog stock is shown below." << endl;
    displayCatalog(catalog);
}

// Admin menu for managing the product catalog.
void adminMenu(vector<Product>& catalog, int& nextProductId) {
    int choice;

    do {
        cout << endl;
        cout << "========== ADMIN MENU ==========" << endl;
        cout << "1. View Product Catalog" << endl;
        cout << "2. Add New Product" << endl;
        cout << "3. Update Product" << endl;
        cout << "4. Remove Product" << endl;
        cout << "5. Return to Main Menu" << endl;

        choice = getValidInteger("Enter your choice: ");

        switch (choice) {
        case 1:
            displayCatalog(catalog);
            break;
        case 2:
            addNewProduct(catalog, nextProductId);
            break;
        case 3:
            updateProductInCatalog(catalog);
            break;
        case 4:
            removeProductFromCatalog(catalog);
            break;
        case 5:
            cout << "Returning to main menu." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 5);
}

// Main shopping menu.
void shoppingMenu(User& user, vector<Product>& catalog) {
    int choice;

    do {
        cout << endl;
        cout << "========== ONLINE SHOPPING CENTER ==========" << endl;
        cout << "Logged in as: " << user.getName() << " (" << user.getUserType() << ")" << endl;
        cout << "1. View Product Catalog" << endl;
        cout << "2. Add Product to Cart" << endl;
        cout << "3. View Cart" << endl;
        cout << "4. Update Cart Quantity" << endl;
        cout << "5. Remove Product from Cart" << endl;
        cout << "6. Checkout" << endl;
        cout << "7. Return to Main Menu" << endl;

        choice = getValidInteger("Enter your choice: ");

        switch (choice) {
        case 1:
            displayCatalog(catalog);
            break;
        case 2:
            addItemToCart(user, catalog);
            break;
        case 3:
            displayCart(user, catalog);
            break;
        case 4:
            updateCartQuantity(user, catalog);
            break;
        case 5:
            removeItemFromCart(user);
            break;
        case 6:
            checkout(user, catalog);
            break;
        case 7:
            cout << "Returning to main menu." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 7);
}

// Creates a user based on selected user type.
User* createUser() {
    string name;
    string email;
    string address;
    int userType;

    cout << endl;
    cout << "========== CREATE USER ==========" << endl;

    cout << "Enter your name: ";
    getline(cin, name);

    cout << "Enter your email: ";
    getline(cin, email);

    cout << "Enter your shipping address: ";
    getline(cin, address);

    cout << endl;
    cout << "Select user type:" << endl;
    cout << "1. Regular User - No discount" << endl;
    cout << "2. Premium User - 10% discount" << endl;
    cout << "3. VIP User - 20% discount" << endl;

    userType = getValidInteger("Enter your choice: ");

    if (userType == 2) {
        return new PremiumUser(name, email, address);
    } else if (userType == 3) {
        return new VIPUser(name, email, address);
    } else {
        return new RegularUser(name, email, address);
    }
}

int main() {
    vector<Product> catalog;
    int nextProductId = 4;
    int choice;
    User* currentUser = nullptr;

    // Starter product catalog.
    catalog.push_back(Product(1, "Laptop", "A reliable laptop for school, work, and personal use.", 799.99, 5));
    catalog.push_back(Product(2, "Wireless Mouse", "A comfortable wireless mouse with long battery life.", 24.99, 15));
    catalog.push_back(Product(3, "USB-C Hub", "A compact USB-C hub for connecting multiple devices.", 39.99, 10));

    cout << fixed << setprecision(2);

    do {
        cout << endl;
        cout << "========== MAIN MENU ==========" << endl;
        cout << "1. Create / Change User" << endl;
        cout << "2. Shop Online Store" << endl;
        cout << "3. Admin Product Management" << endl;
        cout << "4. Run Multithreading Simulation" << endl;
        cout << "5. View Product Catalog" << endl;
        cout << "6. Exit Program" << endl;

        choice = getValidInteger("Enter your choice: ");

        switch (choice) {
        case 1:
            if (currentUser != nullptr) {
                delete currentUser;
                currentUser = nullptr;
            }

            currentUser = createUser();
            cout << "User created successfully." << endl;
            break;

        case 2:
            if (currentUser == nullptr) {
                cout << "Please create a user before shopping." << endl;
            } else {
                shoppingMenu(*currentUser, catalog);
            }
            break;

        case 3:
            adminMenu(catalog, nextProductId);
            break;

        case 4:
            runMultithreadingSimulation(catalog);
            break;

        case 5:
            displayCatalog(catalog);
            break;

        case 6:
            cout << "Thank you for using the Online Shopping Center." << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 6);

    if (currentUser != nullptr) {
        delete currentUser;
        currentUser = nullptr;
    }

    return 0;
}
