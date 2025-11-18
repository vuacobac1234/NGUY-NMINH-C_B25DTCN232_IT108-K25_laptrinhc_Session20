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
    int insertPos;
    printf("Nhap vi tri can chen (0 den %d): ", currentCount);
    scanf("%d", &insertPos);
    getchar();
    if (insertPos < 0 || insertPos > currentCount) {
        printf("Vi tri chen khong hop le.\n");
        return 1;
    }
    for (int i = currentCount; i > insertPos; i--) {
        students[i] = students[i - 1];
    }
    students[insertPos].id = currentCount + 1;
    printf("Nhap thong tin sinh vien moi:\n");
    printf("Ten: ");
    fgets(students[insertPos].name, sizeof(students[insertPos].name), stdin);
    printf("Tuoi: ");
    scanf("%d", &students[insertPos].age);
    getchar();
    printf("So dien thoai: ");
    fgets(students[insertPos].phoneNumber, sizeof(students[insertPos].phoneNumber), stdin);
    currentCount++;
    printf("\nDanh sach sinh vien sau khi chen:\n");
    for (int i = 0; i < currentCount; i++) {
        printf("ID: %d\n", students[i].id);
        printf("Ten: %s", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("So dien thoai: %s\n", students[i].phoneNumber);
        printf("------------------------\n");
    }
    return 0;
}