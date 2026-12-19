#include "common.h"

// Global product and customer arrays
struct Product products[MAX_PRODUCTS];
struct Customer customers[MAX_CUSTOMERS];
struct CartItem cart[MAX_CART_ITEMS];

// Current customer and bill
struct Customer currentCustomer;
struct Bill currentBill;

// Counters
int productCount = 0;
int customerCount = 0;
int cartCount = 0;

// Billing settings
float taxRate = 5.0;
float discountThreshold = 1000.0;
float discountRate = 10.0;

// Unique feature settings
int targetStockLevel = 20;

// Sales information
float totalRevenue = 0.0;
