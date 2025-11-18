#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Dish {
    int id;
    char name[50];
    float price;
};

void printMenu(struct Dish menu[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%d. id: %d, name: %s, price: %.2f\n", i + 1, menu[i].id, menu[i].name, menu[i].price);
    }
}

void insertDish(struct Dish menu[], int *count) {
    int pos;
    if (*count >= 100) {
        printf("Menu da day!\n");
        return;
    }
    printf("Nhap vi tri chen (0 den %d): ", *count);
    scanf("%d", &pos);
    getchar();
    if (pos < 0 || pos > *count) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    for (int i = *count; i > pos; i--) {
        menu[i] = menu[i - 1];
    }
    menu[pos].id = *count + 1;
    printf("Nhap ten mon: ");
    fgets(menu[pos].name, sizeof(menu[pos].name), stdin);
    menu[pos].name[strcspn(menu[pos].name, "\n")] = '\0';
    printf("Nhap gia: ");
    scanf("%f", &menu[pos].price);
    (*count)++;
}

void editDish(struct Dish menu[], int count) {
    int pos;
    printf("Nhap vi tri can sua (0 den %d): ", count - 1);
    scanf("%d", &pos);
    getchar();
    if (pos < 0 || pos >= count) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    printf("Nhap ten moi: ");
    fgets(menu[pos].name, sizeof(menu[pos].name), stdin);
    menu[pos].name[strcspn(menu[pos].name, "\n")] = '\0';
    printf("Nhap gia moi: ");
    scanf("%f", &menu[pos].price);
}

void deleteDish(struct Dish menu[], int *count) {
    int pos;
    printf("Nhap vi tri can xoa (0 den %d): ", *count - 1);
    scanf("%d", &pos);
    if (pos < 0 || pos >= *count) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    for (int i = pos; i < *count - 1; i++) {
        menu[i] = menu[i + 1];
    }
    (*count)--;
}

int compareAsc(const void *a, const void *b) {
    float pa = ((struct Dish *)a)->price;
    float pb = ((struct Dish *)b)->price;
    return (pa > pb) - (pa < pb);
}

int compareDesc(const void *a, const void *b) {
    float pa = ((struct Dish *)a)->price;
    float pb = ((struct Dish *)b)->price;
    return (pb > pa) - (pb < pa);
}

void sortMenu(struct Dish menu[], int count) {
    char choice;
    printf("a. Giam dan theo price\n");
    printf("b. Tang dan theo price\n");
    printf("Lua chon: ");
    getchar();
    choice = getchar();
    if (choice == 'a') {
        qsort(menu, count, sizeof(struct Dish), compareDesc);
    } else if (choice == 'b') {
        qsort(menu, count, sizeof(struct Dish), compareAsc);
    } else {
        printf("Lua chon khong hop le!\n");
    }
}

void linearSearch(struct Dish menu[], int count) {
    char keyword[50];
    printf("Nhap ten mon can tim: ");
    getchar();
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(menu[i].name, keyword) == 0) {
            printf("Tim thay: id: %d, name: %s, price: %.2f\n", menu[i].id, menu[i].name, menu[i].price);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay!\n");
}

int binarySearch(struct Dish menu[], int count, char *keyword) {
    int left = 0, right = count - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        int cmp = strcmp(menu[mid].name, keyword);
        if (cmp == 0) return mid;
        else if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void binarySearchWrapper(struct Dish menu[], int count) {
    char keyword[50];
    printf("Nhap ten mon can tim: ");
    getchar();
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';
    qsort(menu, count, sizeof(struct Dish), compareAsc);
    int index = binarySearch(menu, count, keyword);
    if (index != -1) {
        printf("Tim thay: id: %d, name: %s, price: %.2f\n", menu[index].id, menu[index].name, menu[index].price);
    } else {
        printf("Khong tim thay!\n");
    }
}

int main() {
    struct Dish menu[100] = {
        {1, "Pho", 30000},
        {2, "Bun cha", 35000},
        {3, "Com tam", 40000},
        {4, "Banh mi", 20000},
        {5, "Hu tieu", 45000}
    };
    int count = 5;
    int choice;

    do {
        printf("\nMENU\n");
        printf("1. In menu\n");
        printf("2. Them mon an\n");
        printf("3. Sua mon an\n");
        printf("4. Xoa mon an\n");
        printf("5. Sap xep\n");
        printf("6. Tim kiem theo ten\n");
        printf("7. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printMenu(menu, count);
                break;
            case 2:
                insertDish(menu, &count);
                break;
            case 3:
                editDish(menu, count);
                break;
            case 4:
                deleteDish(menu, &count);
                break;
            case 5:
                sortMenu(menu, count);
                break;
            case 6: {
                char sub;
                printf("a. Tim kiem tuyen tinh\n");
                printf("b. Tim kiem nhi phan\n");
                printf("Lua chon: ");
                getchar();
                sub = getchar();
                if (sub == 'a') linearSearch(menu, count);
                else if (sub == 'b') binarySearchWrapper(menu, count);
                else printf("Lua chon khong hop le!\n");
                break;
            }
            case 7:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 7);
    return 0;
}