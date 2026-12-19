#include "common.h"

// Function 1: Record a sale
void recordSale(const struct Bill *bill)
{
    FILE *fp;

    fp = fopen("sales.txt", "a");

    if (fp == NULL)
    {
        printf("\nUnable to save sales record!\n");
        return;
    }

    fprintf(fp, "%d|%d|%.2f|%.2f|%.2f|%.2f|%s\n",
            bill->billID,
            bill->customerID,
            bill->subtotal,
            bill->discount,
            bill->tax,
            bill->finalAmount,
            bill->paymentMethod);

    fclose(fp);

    printf("\nSales record saved successfully!\n");
}

// Function 2: Generate sales report
void generateSalesReport(void)
{
    FILE *fp;
    int billID, customerID;
    float subtotal, discount, tax, finalAmount;
    char paymentMethod[15];
    int count = 0;

    fp = fopen("sales.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo sales records available!\n");
        return;
    }

    printf("\n========== SALES REPORT ==========\n");

    while (fscanf(fp, "%d|%d|%f|%f|%f|%f|%14s",
                  &billID, &customerID,
                  &subtotal, &discount, &tax,
                  &finalAmount, paymentMethod) == 7)
    {
        printf("\nBill ID: %d", billID);
        printf("\nCustomer ID: %d", customerID);
        printf("\nSubtotal: Rs. %.2f", subtotal);
        printf("\nDiscount: Rs. %.2f", discount);
        printf("\nTax: Rs. %.2f", tax);
        printf("\nFinal Amount: Rs. %.2f", finalAmount);
        printf("\nPayment: %s\n", paymentMethod);

        count++;
    }

    printf("\nTotal Bills: %d\n", count);

    fclose(fp);
}

// Function 3: Calculate total revenue
float calculateTotalRevenue(void)
{
    FILE *fp;
    int billID, customerID;
    float subtotal, discount, tax, finalAmount;
    char paymentMethod[15];

    totalRevenue = 0;

    fp = fopen("sales.txt", "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%d|%d|%f|%f|%f|%f|%14s",
                  &billID, &customerID,
                  &subtotal, &discount, &tax,
                  &finalAmount, paymentMethod) == 7)
    {
        totalRevenue += finalAmount;
    }

    fclose(fp);

    return totalRevenue;
}

// Function 4: Check low stock
void checkLowStock(void)
{
    int i, found = 0;

    printf("\n========== LOW STOCK ALERT ==========\n");

    for (i = 0; i < productCount; i++)
    {
        if (products[i].quantity <= products[i].minStock)
        {
            printf("\nProduct: %s", products[i].name);
            printf("\nAvailable Stock: %d",
                   products[i].quantity);
            printf("\nMinimum Stock: %d\n",
                   products[i].minStock);

            found = 1;
        }
    }

    if (!found)
        printf("\nAll products have sufficient stock!\n");
}

// Function 5: Smart reorder suggestion
void suggestReorder(void)
{
    int i, reorderQuantity;

    printf("\n====== SMART REORDER SUGGESTION ======\n");

    for (i = 0; i < productCount; i++)
    {
        if (products[i].quantity <= products[i].minStock)
        {
            reorderQuantity =
                targetStockLevel - products[i].quantity;

            if (reorderQuantity > 0)
            {
                printf("\nProduct: %s", products[i].name);
                printf("\nCurrent Stock: %d",
                       products[i].quantity);
                printf("\nSuggested Order Quantity: %d\n",
                       reorderQuantity);
            }
        }
    }

    printf("\n======================================\n");
}
