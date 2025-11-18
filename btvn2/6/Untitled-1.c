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
    printf("Nhap thong tin sinh vien moi:\n");
    students[currentCount].id = currentCount + 1;
    printf("Ten: ");
    getchar(); // Xóa bộ đệm trước khi dùng fgets
    fgets(students[currentCount].name, sizeof(students[currentCount].name), stdin);
    printf("Tuoi: ");
    scanf("%d", &students[currentCount].age);
    getchar();
    printf("So dien thoai: ");
    fgets(students[currentCount].phoneNumber, sizeof(students[currentCount].phoneNumber), stdin);
    currentCount++;
    printf("\nDanh sach sinh vien sau khi them:\n");
    for (int i = 0; i < currentCount; i++) {
        printf("ID: %d\n", students[i].id);
        printf("Ten: %s", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("So dien thoai: %s\n", students[i].phoneNumber);
        printf("------------------------\n");
    }
    return 0;
}