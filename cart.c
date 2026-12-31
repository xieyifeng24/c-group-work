#include <stdio.h>
#include <string.h>
#define MAX_PRODUCTS 100
#define MAX_CART 100

struct Product
{
    char code[10];
    char name[30];
    float price;
};
 
struct CartItem 
{
    char code[10];
    char name[30];
    float price;
    int quantity;
    float subtotal;
}; 

int loadProducts(struct Product products[])
{
    FILE *fp = fopen("products.txt", "r");

    int count = 0;

    if (fp == NULL)
    {
        printf("Cannot open products.txt!\n");
        return 0;
    }

    while (count < MAX_PRODUCTS &&fscanf(fp, "%9s %29s %f",products[count].code,products[count].name, &products[count].price  ) == 3 )
    {
        count++;
    }

    fclose(fp);

    return count;
}
void displayProducts(struct Product products[], int count)
{
    printf("\n========== PRODUCT LIST ==========\n");

    printf("%-10s %-20s %-10s\n","Code", "Product", "Price");

    for (int i = 0; i < count; i++)
    {
        printf("%-10s %-20s RM %.2f\n",products[i].code,products[i].name,products[i].price);
    }
}

int searchProduct(struct Product products[],int count,char code[])
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(products[i].code, code) == 0)
        {
            return i;
        }
    }

    return -1;
}

void addToCart(struct Product products[], int productCount,struct CartItem cart[],int *cartCount)
{
    char code[10];
    int quantity;
    int index;
    int found = -1;

    printf("\nEnter Product Code: ");

    if (scanf("%9s", code) != 1)
    {
         printf("Invalid product code!\n");

         while (getchar() != '\n');

         return;
    }

    index = searchProduct(products, productCount, code);

    if (index == -1)
    {
        printf("Product not found!\n");
        return;
    }

    printf("Product: %s\n", products[index].name);

    printf("Unit Price: RM %.2f\n",
           products[index].price);

    printf("Enter Quantity: ");

    if (scanf("%d", &quantity) != 1)
    {
        printf("Invalid quantity!\n");

        while (getchar() != '\n');

        return;
    }

    if (quantity <= 0)
    {
        printf("Quantity must be greater than zero!\n");
        return;
    }

    for (int i = 0; i < *cartCount; i++)
    {
        if (strcmp(cart[i].code, code) == 0)
        {
            found = i;
            break;
        }
    }

    if (found != -1)
    {
        cart[found].quantity += quantity;

        cart[found].subtotal =
            cart[found].price * cart[found].quantity;
    }
    else
    {
        if (*cartCount >= MAX_CART)
        {
            printf("Shopping cart is full!\n");
            return;
        }

        strcpy(cart[*cartCount].code, products[index].code);

        strcpy(cart[*cartCount].name, products[index].name);

        cart[*cartCount].price = products[index].price;

        cart[*cartCount].quantity = quantity;

        cart[*cartCount].subtotal =products[index].price * quantity;

        (*cartCount)++;
    }

    printf("Product added successfully!\n");
}

void displayCart(struct CartItem cart[],int cartCount,float total)
{   
    if (cartCount == 0)
    {
        printf("Shopping cart is empty!\n");
        return;
    }

    printf("\n========== SHOPPING CART ==========\n");

    printf("%-12s %-5s %-10s %-10s\n",
           "Product", "Qty", "Price", "Subtotal");

    for (int i = 0; i < cartCount; i++)
    {
        printf("%-12s %-5d RM %.2f RM %.2f\n",cart[i].name,cart[i].quantity,cart[i].price,cart[i].subtotal);
    }

    printf("-----------------------------------\n");

    printf("Total: RM %.2f\n",total);
}
float calculateTotal(struct CartItem cart[],int cartCount)
{
    float total = 0;

    for (int i = 0; i < cartCount; i++)
    {
        total += cart[i].subtotal;
    }

    return total;
}

void shoppingSystem()
{
    struct Product products[MAX_PRODUCTS];
    struct CartItem cart[MAX_CART];

    int productCount;
    int cartCount = 0;
    int choice;

    productCount = loadProducts(products);

    if (productCount == 0)
    {
        printf("No products available!\n");
        return;
    }

    while (1)
    {
        printf("\n========== FRUIT SALES SYSTEM ==========\n");
        printf("1. Display Products\n");
        printf("2. Add Product to Cart\n");
        printf("3. View Shopping Cart\n");
        printf("4. Confirm Order\n");
        printf("5. Cancel Order\n");
        printf("0. Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");

            while (getchar() != '\n');

            continue;
        }

        switch (choice)
        {
            case 1:
                displayProducts(products, productCount);
                break;

            case 2:
                addToCart(products,productCount,cart,&cartCount);
                break;

            case 3:
            {
                float total = calculateTotal(cart, cartCount);

                displayCart(cart, cartCount, total);
                break;
            }

            case 4:
            {
                float total = calculateTotal(cart, cartCount);

                if (cartCount == 0)
                {
                    printf("Shopping cart is empty!\n");
                    break;
                }

                displayCart(cart, cartCount, total);

                printf("\nOrder confirmed!\n");
                
                return;
            }

            case 5:
                cartCount = 0;
                printf("Order cancelled!\n");
                return;

            case 0:
                return;

            default:
                printf("Invalid choice!\n");
        }
    }
}

