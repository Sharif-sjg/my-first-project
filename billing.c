#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define TAX_RATE 0.15  // 15% VAT


typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} MenuItem;


typedef struct {
    int item_id;
    char item_name[50];
    float price;
    int quantity;
    float total;
} OrderItem;


typedef struct {
    int bill_no;
    char date[20];
    char time[20];
    OrderItem *items;
    int item_count;
    float subtotal;
    float tax;
    float total;
} Bill;


MenuItem menu[MAX_ITEMS];
int menu_count = 0;
Bill *bills = NULL;
int bill_count = 0;


void initialize_menu();
void display_menu();
int add_menu_item();
void update_menu_item();
void delete_menu_item();
void take_order();
void generate_bill();
void display_bill(Bill *bill);
void save_bill_to_file(Bill *bill);
void view_previous_bills();
void load_previous_bills();
void free_memory();

int main() {
    int choice;
    
    initialize_menu();
    load_previous_bills();
    
    printf("=========================================\n");
    printf("    RESTAURANT BILLING SYSTEM\n");
    printf("=========================================\n");
    
    do {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Display Menu\n");
        printf("2. Add Menu Item\n");
        printf("3. Update Menu Item\n");
        printf("4. Delete Menu Item\n");
        printf("5. Take Order\n");
        printf("6. Generate Bill\n");
        printf("7. View Previous Bills\n");
        printf("8. Exit\n");
        printf("Enter your choice (1-8): ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                display_menu();
                break;
            case 2:
                add_menu_item();
                break;
            case 3:
                update_menu_item();
                break;
            case 4:
                delete_menu_item();
                break;
            case 5:
                take_order();
                break;
            case 6:
                generate_bill();
                break;
            case 7:
                view_previous_bills();
                break;
            case 8:
                printf("Thank you for using Restaurant Billing System!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 8);
    
    free_memory();
    return 0;
}

void initialize_menu() {
    
    menu[0].id = 1;
    strcpy(menu[0].name, "Chicken Biryani");
    menu[0].price = 220.0;
    menu[0].quantity = 50;
    
    menu[1].id = 2;
    strcpy(menu[1].name, "Beef Kala Bhuna");
    menu[1].price = 180.0;
    menu[1].quantity = 30;
    
    menu[2].id = 3;
    strcpy(menu[2].name, "Fried Rice");
    menu[2].price = 120.0;
    menu[2].quantity = 40;
    
    menu[3].id = 4;
    strcpy(menu[3].name, "Chicken Curry");
    menu[3].price = 150.0;
    menu[3].quantity = 25;
    
    menu[4].id = 5;
    strcpy(menu[4].name, "Coca Cola");
    menu[4].price = 25.0;
    menu[4].quantity = 100;
    
    menu_count = 5;
}

void display_menu() {
    printf("\n--- RESTAURANT MENU ---\n");
    printf("ID\tName\t\t\tPrice\tQuantity\n");
    printf("------------------------------------------------\n");
    
    for(int i = 0; i < menu_count; i++) {
        printf("%d\t%-20s\t%.2f\t%d\n", 
               menu[i].id, menu[i].name, menu[i].price, menu[i].quantity);
    }
}

int add_menu_item() {
    if(menu_count >= MAX_ITEMS) {
        printf("Menu is full! Cannot add more items.\n");
        return 0;
    }
    
    MenuItem new_item;
    printf("\nEnter new menu item details:\n");
    
    new_item.id = menu_count + 1;
    
    printf("Enter item name: ");
    getchar(); 
    fgets(new_item.name, 50, stdin);
    new_item.name[strcspn(new_item.name, "\n")] = 0; // Remove newline
    
    printf("Enter price: ");
    scanf("%f", &new_item.price);
    
    printf("Enter quantity available: ");
    scanf("%d", &new_item.quantity);
    
    menu[menu_count] = new_item;
    menu_count++;
    
    printf("Menu item added successfully!\n");
    return 1;
}

void update_menu_item() {
    int id;
    printf("Enter menu item ID to update: ");
    scanf("%d", &id);
    
    for(int i = 0; i < menu_count; i++) {
        if(menu[i].id == id) {
            printf("Current details: %s - %.2f Tk - %d available\n", 
                   menu[i].name, menu[i].price, menu[i].quantity);
            
            printf("Enter new price: ");
            scanf("%f", &menu[i].price);
            
            printf("Enter new quantity: ");
            scanf("%d", &menu[i].quantity);
            
            printf("Menu item updated successfully!\n");
            return;
        }
    }
    printf("Menu item with ID %d not found!\n", id);
}

void delete_menu_item() {
    int id;
    printf("Enter menu item ID to delete: ");
    scanf("%d", &id);
    
    for(int i = 0; i < menu_count; i++) {
        if(menu[i].id == id) {
            // Shift all items after this one
            for(int j = i; j < menu_count - 1; j++) {
                menu[j] = menu[j + 1];
            }
            menu_count--;
            printf("Menu item deleted successfully!\n");
            return;
        }
    }
    printf("Menu item with ID %d not found!\n", id);
}

void take_order() {
    if(menu_count == 0) {
        printf("No items in menu! Please add items first.\n");
        return;
    }
    
    display_menu();
    
    OrderItem *order_items = NULL;
    int order_count = 0;
    int choice;
    
    printf("\n--- TAKING ORDER ---\n");
    
    do {
        int item_id, quantity;
        
        printf("Enter menu item ID (0 to finish): ");
        scanf("%d", &item_id);
        
        if(item_id == 0) break;
        
        
        int found = 0;
        MenuItem *selected_item = NULL;
        
        for(int i = 0; i < menu_count; i++) {
            if(menu[i].id == item_id) {
                selected_item = &menu[i];
                found = 1;
                break;
            }
        }
        
        if(!found) {
            printf("Invalid menu item ID! Please try again.\n");
            continue;
        }
        
        printf("Enter quantity for %s: ", selected_item->name);
        scanf("%d", &quantity);
        
        if(quantity > selected_item->quantity) {
            printf("Not enough quantity available! Only %d left.\n", selected_item->quantity);
            continue;
        }
        
        
        order_items = realloc(order_items, (order_count + 1) * sizeof(OrderItem));
        
        order_items[order_count].item_id = selected_item->id;
        strcpy(order_items[order_count].item_name, selected_item->name);
        order_items[order_count].price = selected_item->price;
        order_items[order_count].quantity = quantity;
        order_items[order_count].total = selected_item->price * quantity;
        
        
        selected_item->quantity -= quantity;
        
        order_count++;
        printf("Item added to order!\n");
        
    } while(1);
    
    if(order_count > 0) {
        
        bills = realloc(bills, (bill_count + 1) * sizeof(Bill));
        Bill *new_bill = &bills[bill_count];
        
        new_bill->bill_no = bill_count + 1;
        
        
        time_t t = time(NULL);
        struct tm tm = *localtime(&t);
        sprintf(new_bill->date, "%02d-%02d-%d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
        sprintf(new_bill->time, "%02d:%02d:%02d", tm.tm_hour, tm.tm_min, tm.tm_sec);
        
        new_bill->items = order_items;
        new_bill->item_count = order_count;
        
        
        new_bill->subtotal = 0;
        for(int i = 0; i < order_count; i++) {
            new_bill->subtotal += order_items[i].total;
        }
        
        new_bill->tax = new_bill->subtotal * TAX_RATE;
        new_bill->total = new_bill->subtotal + new_bill->tax;
        
        bill_count++;
        
        printf("\nOrder taken successfully! Bill No: %d\n", new_bill->bill_no);
    } else {
        printf("No items were ordered.\n");
        free(order_items);
    }
}

void generate_bill() {
    if(bill_count == 0) {
        printf("No bills available! Please take orders first.\n");
        return;
    }
    
    int bill_no;
    printf("Enter bill number to generate: ");
    scanf("%d", &bill_no);
    
    if(bill_no < 1 || bill_no > bill_count) {
        printf("Invalid bill number!\n");
        return;
    }
    
    Bill *bill = &bills[bill_no - 1];
    display_bill(bill);
    save_bill_to_file(bill);
}

void display_bill(Bill *bill) {
    printf("\n");
    printf("=========================================\n");
    printf("           RESTAURANT BILL\n");
    printf("=========================================\n");
    printf("Bill No: %d\n", bill->bill_no);
    printf("Date: %s\n", bill->date);
    printf("Time: %s\n", bill->time);
    printf("-----------------------------------------\n");
    printf("Item\t\tQty\tPrice\tTotal\n");
    printf("-----------------------------------------\n");
    
    for(int i = 0; i < bill->item_count; i++) {
        printf("%-15s\t%d\t%.2f\t%.2f\n", 
               bill->items[i].item_name, 
               bill->items[i].quantity, 
               bill->items[i].price, 
               bill->items[i].total);
    }
    
    printf("-----------------------------------------\n");
    printf("Subtotal: %.2f Tk\n", bill->subtotal);
    printf("Tax (15%%): %.2f Tk\n", bill->tax);
    printf("Total: %.2f Tk\n", bill->total);
    printf("=========================================\n");
    printf("Thank you for dining with us!\n");
}

void save_bill_to_file(Bill *bill) {
    FILE *file = fopen("restaurant_bills.txt", "a");
    
    if(file == NULL) {
        printf("Error opening file for saving bill!\n");
        return;
    }
    
    fprintf(file, "Bill No: %d\n", bill->bill_no);
    fprintf(file, "Date: %s, Time: %s\n", bill->date, bill->time);
    fprintf(file, "Items:\n");
    
    for(int i = 0; i < bill->item_count; i++) {
        fprintf(file, "  %s - %d x %.2f = %.2f\n", 
                bill->items[i].item_name, 
                bill->items[i].quantity, 
                bill->items[i].price, 
                bill->items[i].total);
    }
    
    fprintf(file, "Subtotal: %.2f Tk\n", bill->subtotal);
    fprintf(file, "Tax: %.2f Tk\n", bill->tax);
    fprintf(file, "Total: %.2f Tk\n", bill->total);
    fprintf(file, "----------------------------------------\n");
    
    fclose(file);
    printf("Bill saved to file successfully!\n");
}

void view_previous_bills() {
    FILE *file = fopen("restaurant_bills.txt", "r");
    
    if(file == NULL) {
        printf("No previous bills found!\n");
        return;
    }
    
    printf("\n--- PREVIOUS BILLS FROM FILE ---\n");
    
    char line[200];
    while(fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    
    fclose(file);
}

void load_previous_bills() {
    
    printf("System initialized with sample menu.\n");
}

void free_memory() {
    
    for(int i = 0; i < bill_count; i++) {
        free(bills[i].items);
    }
    free(bills);
}
