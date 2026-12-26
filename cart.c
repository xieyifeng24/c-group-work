#include <stdio.h>
#include <string.h>
#include "system.h"
int loadProducts(struct Product products[]) {
    FILE *fp = fopen("product.txt", "r");
    int count = 0;
    if (fp == NULL) {
        printf("Cannot open product.txt!\n");
        return 0;
    }
    while (count < 100 && fscanf(fp, "%9s %29s %lf",products[count].code,products[count].name, &products[count].price) == 3) {
        count++;
    }
    fclose(fp);
    return count;
}
void displayProducts(struct Product products[], int count) {
    printf("\n========== PRODUCT LIST ==========\n");
    printf("%-10s %-20s %-10s\n","Code", "Product", "Price");
    for (int i = 0; i < count; i++) {
        printf("%-10s %-20s RM %.2f\n",products[i].code,products[i].name,products[i].price);
    }
}
int searchProduct(struct Product products[],int count,char code[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].code, code) == 0) {
            return i;
        }
    }
    return -1;
}
int addToCart(struct Product products[], int productCount,
              struct CartItem cart[], int cartCount) {
    char code[10];
    int quantity;
    int index;
    int found = -1;
    printf("\nEnter Product Code: ");
    if (scanf("%9s", code) != 1) return cartCount;
    index = searchProduct(products, productCount, code);
    if (index == -1) {
        printf("Product not found!\n");
        return cartCount;
    }
    printf("Product: %s\n", products[index].name);
    printf("Unit Price: RM %.2f\n",
           products[index].price);
    printf("Enter Quantity: ");
    if (scanf("%d", &quantity) != 1) {
        printf("Invalid quantity!\n");
        return cartCount;
    }
    if (quantity <= 0) {
        printf("Quantity must be greater than zero!\n");
        return cartCount;
    }
    for (int i = 0; i < cartCount; i++) {
        if (strcmp(cart[i].code, code) == 0) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        cart[found].quantity += quantity;
        cart[found].subtotal =
            cart[found].price * cart[found].quantity;
    }
    else {
        if (cartCount >= 100) {
            printf("Shopping cart is full!\n");
            return cartCount;
        }
        strcpy(cart[cartCount].code, products[index].code);
        strcpy(cart[cartCount].name, products[index].name);
        cart[cartCount].price = products[index].price;
        cart[cartCount].quantity = quantity;
        cart[cartCount].subtotal = products[index].price * quantity;
        cartCount++;
    }
    printf("Product added successfully!\n");
    return cartCount;
}
void displayCart(struct CartItem cart[], int cartCount){
    double total = 0.0;
    printf("\n========== SHOPPING CART ==========\n");
    printf("%-12s %-5s %-10s %-10s\n",
           "Product", "Qty", "Price", "Subtotal");
    for (int i = 0; i < cartCount; i++) {
        total += cart[i].subtotal;
        printf("%-12s %-5d RM %-7.2f RM %.2f\n",
               cart[i].name, cart[i].quantity, cart[i].price, cart[i].subtotal);
    }
    printf("-----------------------------------\n");
    printf("Total: RM %.2f\n", total);
}
void shoppingSystem(char cashierid[], char name[], int counter) {
    struct Product products[100];
    struct CartItem cart[100];
    int productCount = loadProducts(products);
    int cartCount = 0;
    int choice;
    if (productCount == 0) {
        printf("No products available!\n");
        return;
    }
    while (1) {
        printf("\n========== FRUIT SALES SYSTEM ==========\n");
        printf("1. Display Products\n");
        printf("2. Add Product to Cart\n");
        printf("3. View Shopping Cart\n");
        printf("4. Confirm Order\n");
        printf("5. Cancel Order\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return;
        }
        switch (choice) {
            case 1:
                displayProducts(products, productCount);
                break;
            case 2:
                cartCount = addToCart(products, productCount, cart, cartCount);
                break;
            case 3:
                displayCart(cart, cartCount);
                break;
            case 4:
                if (cartCount == 0) {
                    printf("Shopping cart is empty!\n");
                    break;
                }
                if (checkout(cart, cartCount, cashierid, name, counter)) return;
                break;
            case 5:
                printf("Order cancelled!\n");
                return;
            case 0:
                return;
            default:
                printf("Invalid choice!\n");
        }
    }
}
