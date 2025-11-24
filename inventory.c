#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define FILENAME "inventory.dat"

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char category[MAX_NAME_LENGTH];
    int quantity;
    float price;
    char last_restock[11];
    int min_stock_level;
} Product;

Product products[MAX_PRODUCTS];
int product_count = 0;
int next_id = 1;

void display_menu();
void add_product();
void display_products();
void search_product();
void update_product();
void delete_product();
void restock_product();
void generate_report();
void low_stock_alert();
void save_to_file();
void load_from_file();
void get_current_date(char *date);

int main() {
    load_from_file();
    int choice;
    
    printf("Inventory Management System\n");
    printf("===========================\n");
    
    do {
        display_menu();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: add_product(); break;
            case 2: display_products(); break;
            case 3: search_product(); break;
            case 4: update_product(); break;
            case 5: delete_product(); break;
            case 6: restock_product(); break;
            case 7: generate_report(); break;
            case 8: low_stock_alert(); break;
            case 9: save_to_file(); break;
            case 0: printf("Thank you for using the system!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 0);
    
    return 0;
}

void display_menu() {
    printf("\nMain Menu:\n");
    printf("1. Add New Product\n");
    printf("2. Display All Products\n");
    printf("3. Search Product\n");
    printf("4. Update Product\n");
    printf("5. Delete Product\n");
    printf("6. Restock Product\n");
    printf("7. Generate Report\n");
    printf("8. Low Stock Alert\n");
    printf("9. Save Data\n");
    printf("0. Exit\n");
}

void add_product() {
    if(product_count >= MAX_PRODUCTS) {
        printf("Cannot add more products!\n");
        return;
    }
    
    Product new_product;
    new_product.id = next_id++;
    
    printf("\nAdd New Product:\n");
    
    printf("Product Name: ");
    scanf(" %[^\n]", new_product.name);
    
    printf("Category: ");
    scanf(" %[^\n]", new_product.category);
    
    printf("Quantity: ");
    scanf("%d", &new_product.quantity);
    
    printf("Price: ");
    scanf("%f", &new_product.price);
    
    printf("Minimum Stock Level: ");
    scanf("%d", &new_product.min_stock_level);
    
    get_current_date(new_product.last_restock);
    
    products[product_count++] = new_product;
    printf("Product added successfully! ID: %d\n", new_product.id);
}

void display_products() {
    if(product_count == 0) {
        printf("No products to display!\n");
        return;
    }
    
    printf("\nAll Products:\n");
    printf("============================================================================\n");
    printf("ID  | Name               | Category          | Qty  | Price   | Last Restock\n");
    printf("============================================================================\n");
    
    for(int i = 0; i < product_count; i++) {
        printf("%-3d | %-17s | %-16s | %-4d | %-7.2f | %s\n",
               products[i].id,
               products[i].name,
               products[i].category,
               products[i].quantity,
               products[i].price,
               products[i].last_restock);
    }
}

void search_product() {
    if(product_count == 0) {
        printf("No products to search!\n");
        return;
    }
    
    int choice;
    printf("\nSearch Product:\n");
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("3. Search by Category\n");
    printf("Enter search method: ");
    scanf("%d", &choice);
    
    int found = 0;
    
    switch(choice) {
        case 1: {
            int id;
            printf("Enter product ID: ");
            scanf("%d", &id);
            
            for(int i = 0; i < product_count; i++) {
                if(products[i].id == id) {
                    printf("\nProduct Found:\n");
                    printf("ID: %d\n", products[i].id);
                    printf("Name: %s\n", products[i].name);
                    printf("Category: %s\n", products[i].category);
                    printf("Quantity: %d\n", products[i].quantity);
                    printf("Price: %.2f\n", products[i].price);
                    printf("Last Restock: %s\n", products[i].last_restock);
                    printf("Min Stock Level: %d\n", products[i].min_stock_level);
                    found = 1;
                    break;
                }
            }
            break;
        }
        
        case 2: {
            char name[MAX_NAME_LENGTH];
            printf("Enter product name: ");
            scanf(" %[^\n]", name);
            
            printf("\nProducts with name '%s':\n", name);
            for(int i = 0; i < product_count; i++) {
                if(strcasecmp(products[i].name, name) == 0) {
                    printf("%d - %s - %s - %d - %.2f\n",
                           products[i].id,
                           products[i].category,
                           products[i].last_restock,
                           products[i].quantity,
                           products[i].price);
                    found = 1;
                }
            }
            break;
        }
        
        case 3: {
            char category[MAX_NAME_LENGTH];
            printf("Enter category: ");
            scanf(" %[^\n]", category);
            
            printf("\nProducts in category '%s':\n", category);
            for(int i = 0; i < product_count; i++) {
                if(strcasecmp(products[i].category, category) == 0) {
                    printf("%d - %s - %d - %.2f - %s\n",
                           products[i].id,
                           products[i].name,
                           products[i].quantity,
                           products[i].price,
                           products[i].last_restock);
                    found = 1;
                }
            }
            break;
        }
        
        default:
            printf("Invalid choice!\n");
            return;
    }
    
    if(!found) {
        printf("No products found!\n");
    }
}

void update_product() {
    if(product_count == 0) {
        printf("No products to update!\n");
        return;
    }
    
    int id;
    printf("Enter product ID to update: ");
    scanf("%d", &id);
    
    for(int i = 0; i < product_count; i++) {
        if(products[i].id == id) {
            printf("Current product: %s - Qty: %d - Price: %.2f\n", 
                   products[i].name, products[i].quantity, products[i].price);
            
            printf("Enter new quantity: ");
            scanf("%d", &products[i].quantity);
            
            printf("Enter new price: ");
            scanf("%f", &products[i].price);
            
            printf("Enter new minimum stock level: ");
            scanf("%d", &products[i].min_stock_level);
            
            get_current_date(products[i].last_restock);
            
            printf("Product updated successfully!\n");
            return;
        }
    }
    
    printf("Product not found!\n");
}

void delete_product() {
    if(product_count == 0) {
        printf("No products to delete!\n");
        return;
    }
    
    int id;
    printf("Enter product ID to delete: ");
    scanf("%d", &id);
    
    for(int i = 0; i < product_count; i++) {
        if(products[i].id == id) {
            for(int j = i; j < product_count - 1; j++) {
                products[j] = products[j + 1];
            }
            product_count--;
            printf("Product deleted successfully!\n");
            return;
        }
    }
    
    printf("Product not found!\n");
}

void restock_product() {
    if(product_count == 0) {
        printf("No products to restock!\n");
        return;
    }
    
    int id, quantity;
    printf("Enter product ID to restock: ");
    scanf("%d", &id);
    
    for(int i = 0; i < product_count; i++) {
        if(products[i].id == id) {
            printf("Current quantity: %d\n", products[i].quantity);
            printf("Enter quantity to add: ");
            scanf("%d", &quantity);
            
            products[i].quantity += quantity;
            get_current_date(products[i].last_restock);
            
            printf("Restock successful! New quantity: %d\n", products[i].quantity);
            return;
        }
    }
    
    printf("Product not found!\n");
}

void generate_report() {
    if(product_count == 0) {
        printf("No products for report!\n");
        return;
    }
    
    float total_value = 0;
    int total_items = 0;
    
    for(int i = 0; i < product_count; i++) {
        total_value += products[i].quantity * products[i].price;
        total_items += products[i].quantity;
    }
    
    printf("\nInventory Report:\n");
    printf("=================\n");
    printf("Total Products: %d\n", product_count);
    printf("Total Items: %d\n", total_items);
    printf("Total Inventory Value: $%.2f\n", total_value);
    
    printf("\nProducts by Category:\n");
    printf("---------------------\n");
    
    for(int i = 0; i < product_count; i++) {
        int category_count = 0;
        float category_value = 0;
        
        for(int j = 0; j < product_count; j++) {
            if(strcmp(products[i].category, products[j].category) == 0) {
                category_count++;
                category_value += products[j].quantity * products[j].price;
            }
        }
        
        if(i == 0 || strcmp(products[i].category, products[i-1].category) != 0) {
            printf("%s: %d products, Value: $%.2f\n", 
                   products[i].category, category_count, category_value);
        }
    }
}

void low_stock_alert() {
    if(product_count == 0) {
        printf("No products to check!\n");
        return;
    }
    
    int alert_count = 0;
    
    printf("\nLow Stock Alert:\n");
    printf("================\n");
    
    for(int i = 0; i < product_count; i++) {
        if(products[i].quantity <= products[i].min_stock_level) {
            printf("ALERT: %s (ID: %d) - Stock: %d, Min: %d\n",
                   products[i].name, products[i].id, 
                   products[i].quantity, products[i].min_stock_level);
            alert_count++;
        }
    }
    
    if(alert_count == 0) {
        printf("All products are adequately stocked.\n");
    } else {
        printf("Total products needing restock: %d\n", alert_count);
    }
}

void save_to_file() {
    FILE *file = fopen(FILENAME, "wb");
    if(file == NULL) {
        printf("Error saving file!\n");
        return;
    }
    
    fwrite(&product_count, sizeof(int), 1, file);
    fwrite(&next_id, sizeof(int), 1, file);
    fwrite(products, sizeof(Product), product_count, file);
    
    fclose(file);
    printf("Data saved successfully!\n");
}

void load_from_file() {
    FILE *file = fopen(FILENAME, "rb");
    if(file == NULL) {
        printf("No previous data found.\n");
        return;
    }
    
    fread(&product_count, sizeof(int), 1, file);
    fread(&next_id, sizeof(int), 1, file);
    fread(products, sizeof(Product), product_count, file);
    
    fclose(file);
    printf("Data loaded successfully! (%d products)\n", product_count);
}

void get_current_date(char *date) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(date, "%04d-%02d-%02d", 
            tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}
