#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 100
#define MAX_CART_ITEMS 50

// Product identification
union ProductID {
    char barcode[30];
    char qrReference[30];
};

// Product structure
struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
    int minStock;
    int idType;
    union ProductID identifier;
};

// Customer structure
struct Customer {
    int customerID;
    char name[50];
    char phone[15];
};

// Cart structure
struct CartItem {
    int productID;
    int quantity;
    float unitPrice;
};

// Bill structure
struct Bill {
    int billID;
    int customerID;
    float subtotal;
    float discount;
    float tax;
    float finalAmount;
    char paymentMethod[15];
    float amountPaid;
    float change;
};

// Shared variables
extern struct Product products[MAX_PRODUCTS];
extern struct Customer customers[MAX_CUSTOMERS];
extern struct CartItem cart[MAX_CART_ITEMS];

extern struct Customer currentCustomer;
extern struct Bill currentBill;

extern int productCount;
extern int customerCount;
extern int cartCount;

extern float taxRate;
extern float discountThreshold;
extern float discountRate;
extern float totalRevenue;

extern int targetStockLevel;

// Module 1: Product Management
void addProduct(void);
void displayProducts(void);
void searchProduct(void);
void updateStock(void);
void loadProducts(void);
void saveProducts(void);

// Module 2: Customer and Billing
void addCustomer(void);
void displayCustomers(void);
void placeOrder(void);
void generateInvoice(void);

// Module 3: Payment and Discounts
float calculateBill(void);
float applyDiscount(float subtotal);
float calculateTax(float amount);
void processPayment(struct Bill *bill);

// Module 4: Reports and Stock Alerts
void recordSale(const struct Bill *bill);
void generateSalesReport(void);
float calculateTotalRevenue(void);
void checkLowStock(void);
void suggestReorder(void);

#endif
