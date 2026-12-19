#include "common.h"

int main(void)
{
    int choice;
    float subtotal, discount, tax;

    loadProducts();

    do
    {
        printf("\n====================================\n");
        printf("   RETAIL SHOP MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Update Stock\n");
        printf("5. Add Customer\n");
        printf("6. Display Customers\n");
        printf("7. Place Order and Generate Bill\n");
        printf("8. Sales Report\n");
        printf("9. Low Stock Alert\n");
        printf("10. Smart Reorder Suggestion\n");
        printf("11. Total Revenue\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                updateStock();
                break;

            case 5:
                addCustomer();
                break;

            case 6:
                displayCustomers();
                break;

            case 7:
                placeOrder();

                if (cartCount > 0)
                {
                    currentBill.subtotal = calculateBill();

                    discount = applyDiscount(
                        currentBill.subtotal);

                    tax = calculateTax(
                        currentBill.subtotal - discount);

                    currentBill.finalAmount =
                        currentBill.subtotal - discount + tax;

                    processPayment(&currentBill);

                    if (currentBill.amountPaid >=
                        currentBill.finalAmount &&
                        currentBill.finalAmount > 0)
                    {
                        int i, j;

                        for (i = 0; i < cartCount; i++)
                        {
                            for (j = 0; j < productCount; j++)
                            {
                                if (products[j].id ==
                                    cart[i].productID)
                                {
                                    products[j].quantity -=
                                        cart[i].quantity;
                                    break;
                                }
                            }
                        }

                        saveProducts();

                        currentBill.billID++;
                        recordSale(&currentBill);
                        generateInvoice();

                        currentBill.amountPaid = 0;
                        currentBill.change = 0;
                    }
                }
                break;

            case 8:
                generateSalesReport();
                break;

            case 9:
                checkLowStock();
                break;

            case 10:
                suggestReorder();
                break;

            case 11:
                printf("\nTotal Revenue: Rs. %.2f\n",
                       calculateTotalRevenue());
                break;

            case 0:
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
