#include <stdio.h>
#include <string.h>

#define MAX 100

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void inputContact(struct Contact *c) {
    printf("Nhap ten: ");
    fflush(stdin);
    fgets(c->name, sizeof(c->name), stdin);
    c->name[strcspn(c->name, "\n")] = '\0';

    printf("Nhap so dien thoai: ");
    fflush(stdin);
    fgets(c->phoneNumber, sizeof(c->phoneNumber), stdin);
    c->phoneNumber[strcspn(c->phoneNumber, "\n")] = '\0';

    printf("Nhap email: ");
    fflush(stdin);
    fgets(c->email, sizeof(c->email), stdin);
    c->email[strcspn(c->email, "\n")] = '\0';
}

void displayContact(struct Contact c) {
    printf("Ten: %s | Phone: %s | Email: %s\n", c.name, c.phoneNumber, c.email);
}

int findByName(struct Contact arr[], int n, char name[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(arr[i].name, name) == 0)
            return i;
    }
    return -1;
}

void showMenu() {
    printf("\n+--------------------MENU--------------------+\n");
    printf("|1. Them lien he moi                         |\n");
    printf("|2. Hien thi tat ca lien he                  |\n");
    printf("|3. Tim kiem theo ten                        |\n");
    printf("|4. Xoa lien he theo ten                     |\n");
    printf("|0. Thoat chuong trinh                       |\n");
    printf("+--------------------------------------------+\n");
    printf("Chon lenh: ");
}

int main() {
    struct Contact list[MAX];
    int n = 0;
    int choice;

    do {
        showMenu();
        scanf("%d", &choice);
        getchar(); // d?c ký t? Enter

        switch (choice) {

            case 1:
                if (n >= MAX) {
                    printf("Danh sach da day!\n");
                    break;
                }
                printf("Nhap thong tin lien he:\n");
                inputContact(&list[n]);
                n++;
                printf("Da them lien he!\n");
                break;

            case 2:
                if (n == 0) {
                    printf("Danh sach rong!\n");
                } else {
                    printf("\n--- DANH SACH LIEN HE ---\n");
                    for (int i = 0; i < n; i++)
                        displayContact(list[i]);
                }
                break;

            case 3: {
                if (n == 0) {
                    printf("Danh sach rong!\n");
                    break;
                }
                char name[50];
                printf("Nhap ten can tim: ");
                fflush(stdin);
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';

                int pos = findByName(list, n, name);
                if (pos == -1)
                    printf("Khong tim thay lien he!\n");
                else
                    displayContact(list[pos]);
                break;
            }

            case 4: {
                if (n == 0) {
                    printf("Danh sach rong!\n");
                    break;
                }

                char name[50];
                printf("Nhap ten can xoa: ");
                fflush(stdin);
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';

                int pos = findByName(list, n, name);
                if (pos == -1) {
                    printf("Khong tim thay lien he!\n");
                    break;
                }

                for (int i = pos; i < n - 1; i++) {
                    list[i] = list[i + 1];
                }
                n--;
                printf("Xoa thanh cong!\n");
                break;
            }

            case 0:
                printf("Thoat chuong trinh...\n");
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

