#include "common.h"

// Function 1: Add a new product
void addProduct(void)
{
    if (productCount >= MAX_PRODUCTS)
    {
        printf("\nProduct storage is full!\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &products[productCount].id);

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", products[productCount].name);

    printf("Enter Price: ");
    scanf("%f", &products[productCount].price);

    printf("Enter Quantity: ");
    scanf("%d", &products[productCount].quantity);

    printf("Enter Minimum Stock Level: ");
    scanf("%d", &products[productCount].minStock);

    productCount++;

    saveProducts();

    printf("\nProduct added successfully!\n");
}

// Function 2: Display all products
void displayProducts(void)
{
    int i;

    if (productCount == 0)
    {
        printf("\nNo products available.\n");
        return;
    }

    printf("\n---------- PRODUCT LIST ----------\n");

    for (i = 0; i < productCount; i++)
    {
        printf("\nProduct ID: %d", products[i].id);
        printf("\nName: %s", products[i].name);
        printf("\nPrice: %.2f", products[i].price);
        printf("\nQuantity: %d", products[i].quantity);
        printf("\nMinimum Stock: %d\n", products[i].minStock);
    }
}

// Function 3: Search product
void searchProduct(void)
{
    int id, i;

    printf("\nEnter Product ID to search: ");
    scanf("%d", &id);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            printf("\nProduct Found!");
            printf("\nName: %s", products[i].name);
            printf("\nPrice: %.2f", products[i].price);
            printf("\nQuantity: %d\n", products[i].quantity);
            return;
        }
    }

    printf("\nProduct not found!\n");
}

// Function 4: Update stock
void updateStock(void)
{
    int id, quantity, i;

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            printf("Enter new quantity: ");
            scanf("%d", &quantity);

            if (quantity < 0)
            {
                printf("Quantity cannot be negative!\n");
                return;
            }

            products[i].quantity = quantity;

            saveProducts();

            printf("\nStock updated successfully!\n");
            return;
        }
    }

    printf("\nProduct not found!\n");
}

// Save products to file
void saveProducts(void)
{
    FILE *fp;
    int i;

    fp = fopen("products.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to save products!\n");
        return;
    }

    for (i = 0; i < productCount; i++)
    {
        fprintf(fp, "%d|%s|%.2f|%d|%d\n",
                products[i].id,
                products[i].name,
                products[i].price,
                products[i].quantity,
                products[i].minStock);
    }

    fclose(fp);
}

// Load products from file
void loadProducts(void)
{
    FILE *fp;

    fp = fopen("products.txt", "r");

    if (fp == NULL)
        return;

    productCount = 0;

    while (productCount < MAX_PRODUCTS &&
           fscanf(fp, "%d|%49[^|]|%f|%d|%d",
                  &products[productCount].id,
                  products[productCount].name,
                  &products[productCount].price,
                  &products[productCount].quantity,
                  &products[productCount].minStock) == 5)
    {
        productCount++;
    }

    fclose(fp);
}
