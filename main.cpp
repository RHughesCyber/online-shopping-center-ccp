#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Product {
private:
    int productID;
    string name;
    string category;
    double price;
    int quantity;

public:
    Product(int id, string productName, string productCategory, double productPrice, int productQuantity) {
        productID = id;
        name = productName;
        category = productCategory;
        price = productPrice;
        quantity = productQuantity;
    }

    int getProductID() {
        return productID;
    }

    string getName() {
        return name;
    }

    string getCategory() {
        return category;
    }

    double getPrice() {
        return price;
    }

    int getQuantity() {
        return quantity;
    }

    void setQuantity(int newQuantity) {
        quantity = newQuantity;
    }

    void displayProduct() {
        cout << left << setw(10) << productID
             << setw(20) << name
             << setw(15) << category
             << "$" << fixed << setprecision(2) << setw(10) << price
             << quantity << endl;
    }
};

class Customer {
protected:
    string customerName;

public:
    Customer(string name) {
        customerName = name;
    }

    virtual double calculateFinalTotal(double cartTotal) {
        return cartTotal;
    }

    virtual void displayCustomerType() {
        cout << "\nCustomer Type: Regular Customer\n";
    }
};

class PremiumCustomer : public Customer {
public:
    PremiumCustomer(string name) : Customer(name) {
    }

    double calculateFinalTotal(double cartTotal) override {
        return cartTotal * 0.90;
    }

    void displayCustomerType() override {
        cout << "\nCustomer Type: Premium Customer\n";
        cout << "Premium Discount Applied: 10%\n";
    }
};

class ShoppingCart {
private:
    vector<Product> cartItems;

public:
    void addItem(Product product) {
        cartItems.push_back(product);
        cout << "\n" << product.getName() << " has been added to your cart.\n";
    }

    void viewCart() {
        if (cartItems.empty()) {
            cout << "\nYour cart is currently empty.\n";
            return;
        }

        cout << "\nShopping Cart\n";
        cout << "-------------------------------------------------------------\n";
        cout << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Category"
             << setw(11) << "Price"
             << "Stock" << endl;
        cout << "-------------------------------------------------------------\n";

        for (Product product : cartItems) {
            product.displayProduct();
        }

        cout << "-------------------------------------------------------------\n";
        cout << "Cart Total: $" << fixed << setprecision(2) << calculateTotal() << endl;
    }

    double calculateTotal() {
        double total = 0.0;

        for (Product product : cartItems) {
            total += product.getPrice();
        }

        return total;
    }

    bool isEmpty() {
        return cartItems.empty();
    }
};

class Store {
private:
    vector<Product> products;

public:
    void addProduct(Product product) {
        products.push_back(product);
    }

    void displayProducts() {
        cout << "\nAvailable Products\n";
        cout << "-------------------------------------------------------------\n";
        cout << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Category"
             << setw(11) << "Price"
             << "Stock" << endl;
        cout << "-------------------------------------------------------------\n";

        for (Product product : products) {
            product.displayProduct();
        }

        cout << "-------------------------------------------------------------\n";
    }

    Product getProductByID(int id) {
        for (Product product : products) {
            if (product.getProductID() == id) {
                return product;
            }
        }

        return Product(0, "Not Found", "None", 0.00, 0);
    }

    bool updateInventory(int id, int newQuantity) {
        for (int i = 0; i < products.size(); i++) {
            if (products[i].getProductID() == id) {
                products[i].setQuantity(newQuantity);
                return true;
            }
        }

        return false;
    }
};

void displayMainMenu() {
    cout << "\n=====================================\n";
    cout << "      Online Shopping Center\n";
    cout << "=====================================\n";
    cout << "1. View Products\n";
    cout << "2. Add Product to Cart\n";
    cout << "3. View Cart\n";
    cout << "4. Checkout as Regular Customer\n";
    cout << "5. Checkout as Premium Customer\n";
    cout << "6. Admin Menu\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

void displayAdminMenu() {
    cout << "\n=====================================\n";
    cout << "          Admin Menu\n";
    cout << "=====================================\n";
    cout << "1. View Products\n";
    cout << "2. Add New Product\n";
    cout << "3. Update Product Inventory\n";
    cout << "4. Return to Main Menu\n";
    cout << "Enter your choice: ";
}

void checkout(Customer& customer, ShoppingCart& cart) {
    if (cart.isEmpty()) {
        cout << "\nYour cart is empty. Please add products before checkout.\n";
        return;
    }

    double cartTotal = cart.calculateTotal();
    double finalTotal = customer.calculateFinalTotal(cartTotal);

    customer.displayCustomerType();

    cout << fixed << setprecision(2);
    cout << "Original Cart Total: $" << cartTotal << endl;
    cout << "Final Total: $" << finalTotal << endl;
    cout << "\nThank you for your purchase!\n";
}

void adminMenu(Store& store) {
    int adminChoice;
    int productID;
    string name;
    string category;
    double price;
    int quantity;

    do {
        displayAdminMenu();
        cin >> adminChoice;

        if (adminChoice == 1) {
            store.displayProducts();
        }
        else if (adminChoice == 2) {
            cout << "\nEnter new product ID: ";
            cin >> productID;

            cin.ignore();

            cout << "Enter product name: ";
            getline(cin, name);

            cout << "Enter product category: ";
            getline(cin, category);

            cout << "Enter product price: ";
            cin >> price;

            cout << "Enter product quantity: ";
            cin >> quantity;

            store.addProduct(Product(productID, name, category, price, quantity));

            cout << "\nNew product has been added successfully.\n";
        }
        else if (adminChoice == 3) {
            store.displayProducts();

            cout << "\nEnter the product ID you want to update: ";
            cin >> productID;

            cout << "Enter the new inventory quantity: ";
            cin >> quantity;

            if (store.updateInventory(productID, quantity)) {
                cout << "\nInventory updated successfully.\n";
            }
            else {
                cout << "\nProduct not found. Inventory was not updated.\n";
            }
        }
        else if (adminChoice == 4) {
            cout << "\nReturning to main menu.\n";
        }
        else {
            cout << "\nInvalid admin choice. Please try again.\n";
        }

    } while (adminChoice != 4);
}

int main() {
    Store myStore;
    ShoppingCart myCart;

    myStore.addProduct(Product(101, "Laptop", "Electronics", 799.99, 10));
    myStore.addProduct(Product(102, "Headphones", "Electronics", 49.99, 25));
    myStore.addProduct(Product(103, "Backpack", "Accessories", 39.99, 15));
    myStore.addProduct(Product(104, "Notebook", "School", 4.99, 100));
    myStore.addProduct(Product(105, "Coffee Mug", "Kitchen", 12.99, 30));

    int choice;
    int productID;

    do {
        displayMainMenu();
        cin >> choice;

        if (choice == 1) {
            myStore.displayProducts();
        }
        else if (choice == 2) {
            myStore.displayProducts();

            cout << "\nEnter the product ID you want to add to your cart: ";
            cin >> productID;

            Product selectedProduct = myStore.getProductByID(productID);

            if (selectedProduct.getProductID() != 0) {
                myCart.addItem(selectedProduct);
            }
            else {
                cout << "\nProduct not found. Please try again.\n";
            }
        }
        else if (choice == 3) {
            myCart.viewCart();
        }
        else if (choice == 4) {
            Customer regularCustomer("Regular Customer");
            checkout(regularCustomer, myCart);
        }
        else if (choice == 5) {
            PremiumCustomer premiumCustomer("Premium Customer");
            checkout(premiumCustomer, myCart);
        }
        else if (choice == 6) {
            adminMenu(myStore);
        }
        else if (choice == 7) {
            cout << "\nThank you for visiting the Online Shopping Center!\n";
        }
        else {
            cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 7);

    return 0;
}
