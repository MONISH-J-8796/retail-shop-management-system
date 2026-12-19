#include "common.h"

// Function 1: Add customer
void addCustomer(void)
{
    if (customerCount >= MAX_CUSTOMERS)
    {
        printf("\nCustomer storage is full!\n");
        return;
    }

    printf("\nEnter Customer ID: ");
    scanf("%d", &customers[customerCount].customerID);

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", customers[customerCount].name);

    printf("Enter Phone Number: ");
    scanf(" %14s", customers[customerCount].phone);

    customerCount++;

    printf("\nCustomer added successfully!\n");
}

// Function 2: Display customers
void displayCustomers(void)
{
    int i;

    if (customerCount == 0)
    {
        printf("\nNo customers available.\n");
        return;
    }

    printf("\n---------- CUSTOMER LIST ----------\n");

    for (i = 0; i < customerCount; i++)
    {
        printf("\nCustomer ID: %d", customers[i].customerID);
        printf("\nName: %s", customers[i].name);
        printf("\nPhone: %s\n", customers[i].phone);
    }
}

// Function 3: Place order
void placeOrder(void)
{
    int customerID, productID, quantity;
    int i, found;

    cartCount = 0;

    printf("\nEnter Customer ID: ");
    scanf("%d", &customerID);

    found = 0;

    for (i = 0; i < customerCount; i++)
    {
        if (customers[i].customerID == customerID)
        {
            currentCustomer = customers[i];
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nCustomer not found! Add customer first.\n");
        return;
    }

    while (cartCount < MAX_CART_ITEMS)
    {
        printf("\nEnter Product ID (0 to finish): ");
        scanf("%d", &productID);

        if (productID == 0)
            break;

        found = 0;

        for (i = 0; i < productCount; i++)
        {
            if (products[i].id == productID)
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            printf("\nProduct not found!\n");
            continue;
        }

        printf("Enter Quantity: ");
        scanf("%d", &quantity);

        if (quantity <= 0)
        {
            printf("\nInvalid quantity!\n");
            continue;
        }

        if (quantity > products[i].quantity)
        {
            printf("\nInsufficient stock! Available: %d\n",
                   products[i].quantity);
            continue;
        }

        cart[cartCount].productID = productID;
        cart[cartCount].quantity = quantity;
        cart[cartCount].unitPrice = products[i].price;

        cartCount++;

        printf("\nProduct added to cart!\n");
    }

    if (cartCount == 0)
        printf("\nNo items added to the order.\n");
}

// Function 4: Generate invoice
void generateInvoice(void)
{
    int i, j;
    float total = 0;

    printf("\n========== CUSTOMER INVOICE ==========\n");
    printf("Customer: %s\n", currentCustomer.name);
    printf("Customer ID: %d\n", currentCustomer.customerID);

    printf("\nProduct\t\tQty\tPrice\tTotal\n");

    for (i = 0; i < cartCount; i++)
    {
        for (j = 0; j < productCount; j++)
        {
            if (products[j].id == cart[i].productID)
            {
                total += cart[i].quantity * cart[i].unitPrice;

                printf("%s\t%d\t%.2f\t%.2f\n",
                       products[j].name,
                       cart[i].quantity,
                       cart[i].unitPrice,
                       cart[i].quantity * cart[i].unitPrice);

                break;
            }
        }
    }

    printf("--------------------------------------\n");
    printf("Subtotal: Rs. %.2f\n", total);
    printf("Discount: Rs. %.2f\n", currentBill.discount);
    printf("Tax: Rs. %.2f\n", currentBill.tax);
    printf("Final Amount: Rs. %.2f\n", currentBill.finalAmount);
    printf("Payment Method: %s\n", currentBill.paymentMethod);
    printf("======================================\n");
}
