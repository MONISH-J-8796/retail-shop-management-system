#include "common.h"

// Function 1: Calculate subtotal
float calculateBill(void)
{
    int i;
    float subtotal = 0;

    for (i = 0; i < cartCount; i++)
    {
        subtotal += cart[i].quantity * cart[i].unitPrice;
    }

    currentBill.subtotal = subtotal;

    return subtotal;
}

// Function 2: Apply discount
float applyDiscount(float subtotal)
{
    float discount = 0;

    if (subtotal >= discountThreshold)
    {
        discount = subtotal * discountRate / 100;
    }

    currentBill.discount = discount;

    return discount;
}

// Function 3: Calculate tax
float calculateTax(float amount)
{
    float tax;

    tax = amount * taxRate / 100;

    currentBill.tax = tax;

    return tax;
}

// Function 4: Process payment
void processPayment(struct Bill *bill)
{
    float amount;

    printf("\n========== PAYMENT DETAILS ==========\n");

    printf("Subtotal: Rs. %.2f\n", bill->subtotal);
    printf("Discount: Rs. %.2f\n", bill->discount);
    printf("Tax: Rs. %.2f\n", bill->tax);
    printf("Final Amount: Rs. %.2f\n", bill->finalAmount);

    printf("\nSelect Payment Method:\n");
    printf("1. Cash\n");
    printf("2. Card\n");
    printf("3. UPI\n");
    printf("Enter choice: ");

    {
        int choice;
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                strcpy(bill->paymentMethod, "Cash");
                break;

            case 2:
                strcpy(bill->paymentMethod, "Card");
                break;

            case 3:
                strcpy(bill->paymentMethod, "UPI");
                break;

            default:
                printf("Invalid choice! Payment cancelled.\n");
                return;
        }
    }

    printf("Enter amount paid: Rs. ");
    scanf("%f", &amount);

    if (amount < bill->finalAmount)
    {
        printf("\nInsufficient payment! Payment cancelled.\n");
        return;
    }

    bill->amountPaid = amount;
    bill->change = amount - bill->finalAmount;

    printf("\nPayment successful!\n");
    printf("Amount Paid: Rs. %.2f\n", bill->amountPaid);
    printf("Change: Rs. %.2f\n", bill->change);
}
