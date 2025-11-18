#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    char phoneNumber[15];
};

int main() {
    struct Student students[50] = {
        {1, "Nguyen minh duc", 20, "0123456789"},
        {2, "bui quang huy", 21, "0987654321"},
        {3, "Nghiem dinh binh", 22, "0911222333"},
        {4, "tokuda", 23, "0909090909"},
        {5, "nobita", 24, "0888888888"}
    };

    int currentCount = 5;
    int deleteId, found = 0;

    printf("Nhap ID sinh vien can xoa: ");
    scanf("%d", &deleteId);

    for (int i = 0; i < currentCount; i++) {
        if (students[i].id == deleteId) {
            found = 1;
            for (int j = i; j < currentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            currentCount--;
            break;
        }
    }

    if (!found) {
        printf("Khong tim thay sinh vien co ID %d\n", deleteId);
    }

    printf("\nDanh sach sinh vien sau khi xoa:\n");
    for (int i = 0; i < currentCount; i++) {
        printf("ID: %d\n", students[i].id);
        printf("Ten: %s\n", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("So dien thoai: %s\n", students[i].phoneNumber);
        printf("------------------------\n");
    }

    return 0;
}