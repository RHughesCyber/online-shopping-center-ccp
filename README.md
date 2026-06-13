# Online Shopping Center
## Project Description

This project is a C++ console-based online shopping center. The program allows users to view products, add products to a shopping cart, view the cart, and complete checkout as either a regular customer or a premium customer. The project also includes an admin menu that allows an administrator to view products, add new products, and update product inventory.

The purpose of this project is to demonstrate object-oriented programming principles in C++, including encapsulation, inheritance, and polymorphism. The system is designed to be simple, organized, and easy to understand while still showing the structure of a real online shopping platform.

## Features
- View available products
- Add products to a shopping cart
- View shopping cart and total price
- Checkout as a regular customer
- Checkout as a premium customer with a 10% discount
- Admin menu for product management
- Add new products
- Update product inventory
- Menu-driven user interface
## Object-Oriented Programming Concepts Used
Encapsulation

The Product class uses private data members such as product ID, name, category, price, and quantity. These values are accessed and updated through public class functions. This helps protect the data and keeps the program organized.

Inheritance

The PremiumCustomer class inherits from the Customer class. This allows the premium customer to reuse the basic customer structure while adding special behavior, such as a discount during checkout.

Polymorphism

The checkout system uses polymorphism by allowing regular customers and premium customers to calculate the final total differently. The regular customer pays the full cart total, while the premium customer receives a 10% discount.

## Main Classes
- Product: Stores product information such as ID, name, category, price, and quantity.
- Store: Manages the product list and inventory updates.
- ShoppingCart: Stores selected products, displays the cart, and calculates the cart total.
- Customer: Represents a regular customer.
- PremiumCustomer: Represents a premium customer with discount benefits.
## How to Run the Program
1. Open the project in Code::Blocks.
2. Open main.cpp.
3. Build and run the program.
4. Use the menu options to view products, add items to the cart, checkout, or access the admin menu.
## Author

Ricky Hughes
