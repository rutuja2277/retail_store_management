#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GST_RATE 0.18
#define MAX_NAME 50
#define MAX_CART 50

typedef struct {
    int id;
    char name[MAX_NAME];
    float price;
} Product;

typedef struct {
    Product product;
    int quantity;
} CartItem;

CartItem cart[MAX_CART];
int cartCount = 0;

// Function prototypes
void customerMenu();
void adminMenu();
void viewProducts();
void addProduct();
void updateProduct();
void addToCart();
void viewCart();
void checkout();

// -------------------- MAIN --------------------
int main() {
    int choice;

    while (1) {
        printf("\n=== ONLINE RETAIL STORE ===\n");
        printf("1. Customer\n");
        printf("2. Admin\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: customerMenu(); break;
            case 2: adminMenu(); break;
            case 3: printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

// -------------------- CUSTOMER MENU --------------------
void customerMenu() {
    int choice;
    while (1) {
        printf("\n--- CUSTOMER MENU ---\n");
        printf("1. View Products\n");
        printf("2. Add to Cart\n");
        printf("3. View Cart\n");
        printf("4. Checkout\n");
        printf("5. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: viewProducts(); break;
            case 2: addToCart(); break;
            case 3: viewCart(); break;
            case 4: checkout(); break;
            case 5: return;
            default: printf("Invalid choice!\n");
        }
    }
}

// -------------------- ADMIN MENU --------------------
void adminMenu() {
    int choice;
    while (1) {
        printf("\n--- ADMIN MENU ---\n");
        printf("1. View Products\n");
        printf("2. Add Product\n");
        printf("3. Update Product\n");
        printf("4. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: viewProducts(); break;
            case 2: addProduct(); break;
            case 3: updateProduct(); break;
            case 4: return;
            default: printf("Invalid choice!\n");
        }
    }
}

// -------------------- VIEW PRODUCTS --------------------
void viewProducts() {
    FILE *fp = fopen("products.txt", "r");
    if (!fp) {
        printf("No products available. (products.txt not found)\n");
        return;
    }

    Product p;
    printf("\n--- PRODUCT LIST ---\n");
    while (fscanf(fp, "%d %s %f", &p.id, p.name, &p.price) == 3) {
        printf("ID: %d | Name: %s | Price: %.2f\n", p.id, p.name, p.price);
    }
    fclose(fp);
}

// -------------------- ADD PRODUCT --------------------
void addProduct() {
    FILE *fp = fopen("products.txt", "a");
    if (!fp) {
        printf("Error opening products.txt!\n");
        return;
    }

    Product p;
    printf("Enter Product ID: ");
    scanf("%d", &p.id);
    printf("Enter Product Name: ");
    scanf("%s", p.name);
    printf("Enter Product Price: ");
    scanf("%f", &p.price);

    fprintf(fp, "%d %s %.2f\n", p.id, p.name, p.price);
    fclose(fp);

    printf("Product added successfully!\n");
}

// -------------------- UPDATE PRODUCT --------------------
void updateProduct() {
    FILE *fp = fopen("products.txt", "r");
    if (!fp) {
        printf("No products available!\n");
        return;
    }

    Product products[100];
    int count = 0;
    while (fscanf(fp, "%d %s %f", &products[count].id, products[count].name, &products[count].price) == 3) {
        count++;
    }
    fclose(fp);

    int id, i, found = 0;
    printf("Enter Product ID to update: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (products[i].id == id) {
            found = 1;
            printf("Enter new name: ");
            scanf("%s", products[i].name);
            printf("Enter new price: ");
            scanf("%f", &products[i].price);
            break;
        }
    }

    if (!found) {
        printf("Product not found!\n");
        return;
    }

    fp = fopen("products.txt", "w");
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %s %.2f\n", products[i].id, products[i].name, products[i].price);
    }
    fclose(fp);

    printf("Product updated successfully!\n");
}

// -------------------- ADD TO CART --------------------
void addToCart() {
    int id, qty;
    FILE *fp = fopen("products.txt", "r");
    if (!fp) {
        printf("No products available!\n");
        return;
    }

    Product p;
    printf("Enter Product ID to add to cart: ");
    scanf("%d", &id);

    int found = 0;
    while (fscanf(fp, "%d %s %f", &p.id, p.name, &p.price) == 3) {
        if (p.id == id) {
            found = 1;
            printf("Enter quantity: ");
            scanf("%d", &qty);

            cart[cartCount].product = p;
            cart[cartCount].quantity = qty;
            cartCount++;

            printf("Added to cart!\n");
            break;
        }
    }
    fclose(fp);

    if (!found) printf("Product not found!\n");
}

// -------------------- VIEW CART --------------------
void viewCart() {
    if (cartCount == 0) {
        printf("Cart is empty!\n");
        return;
    }

    printf("\n--- CART ---\n");
    for (int i = 0; i < cartCount; i++) {
        printf("%s x%d = %.2f\n", cart[i].product.name, cart[i].quantity,
               cart[i].product.price * cart[i].quantity);
    }
}

// -------------------- CHECKOUT --------------------
void checkout() {
    if (cartCount == 0) {
        printf("Cart is empty!\n");
        return;
    }

    float total = 0;
    printf("\n--- INVOICE ---\n");
    for (int i = 0; i < cartCount; i++) {
        float subtotal = cart[i].product.price * cart[i].quantity;
        printf("%s x%d = %.2f\n", cart[i].product.name, cart[i].quantity, subtotal);
        total += subtotal;
    }

    float gst = total * GST_RATE;
    float grandTotal = total + gst;

    printf("\nSubtotal: %.2f", total);
    printf("\nGST (18%%): %.2f", gst);
    printf("\nTOTAL: %.2f\n", grandTotal);

    cartCount = 0; // clear cart after checkout
}
