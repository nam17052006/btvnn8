/*
  từ file Session8-b1.c tạo file Session8-b2.c
  Viết thêm chức năng nhập tối đa 5 sinh viên và in ra màn hình.
*/
#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 5

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

static void printHeader(void) {
    printf("+------+------------------------------+-----+------+\n");
    printf("| ID   | Name                         | Age | GPA  |\n");
    printf("+------+------------------------------+-----+------+\n");
}

static void printStudent(const Student *s) {
    printf("| %-4d | %-28s | %-3d | %-4.2f |\n", s->id, s->name, s->age, s->gpa);
}

static void printFooter(void) {
    printf("+------+------------------------------+-----+------+\n");
}

static void clearStdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

static int inputInt(const char *prompt, int minVal, int maxVal) {
    int value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clearStdin();
            if ((minVal == maxVal && minVal == 0) || (value >= minVal && value <= maxVal)) {
                return value;
            }
            printf("Gia tri hop le trong khoang [%d..%d]. Vui long nhap lai.\n", minVal, maxVal);
        } else {
            clearStdin();
            printf("Nhap sai dinh dang. Vui long nhap so nguyen.\n");
        }
    }
}

static float inputFloat(const char *prompt, float minVal, float maxVal) {
    float value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%f", &value) == 1) {
            clearStdin();
            if (value >= minVal && value <= maxVal) {
                return value;
            }
            printf("Gia tri hop le trong khoang [%.2f..%.2f]. Vui long nhap lai.\n", minVal, maxVal);
        } else {
            clearStdin();
            printf("Nhap sai dinh dang. Vui long nhap so thuc.\n");
        }
    }
}

static void inputString(const char *prompt, char *buffer, size_t bufferSize) {
    printf("%s", prompt);
    if (fgets(buffer, (int)bufferSize, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    } else {
        // In case of EOF, set empty string
        if (bufferSize > 0) buffer[0] = '\0';
        clearStdin();
    }
}

static int inputStudents(Student *students, int maxStudents) {
    int n = inputInt("Nhap so luong sinh vien (0-5): ", 0, maxStudents);
    for (int i = 0; i < n; ++i) {
        printf("\n-- Nhap sinh vien thu %d --\n", i + 1);
        students[i].id = inputInt("ID: ", 0, 2147483647);
        inputString("Ten: ", students[i].name, sizeof(students[i].name));
        students[i].age = inputInt("Tuoi: ", 0, 150);
        students[i].gpa = inputFloat("GPA (0.0 - 4.0): ", 0.0f, 4.0f);
    }
    return n;
}

int main(void) {
    Student students[MAX_STUDENTS];
    printf("Nhap danh sach sinh vien (toi da %d):\n", MAX_STUDENTS);
    int n = inputStudents(students, MAX_STUDENTS);

    printf("\nDanh sach sinh vien vua nhap:\n\n");
    printHeader();
    for (int i = 0; i < n; ++i) {
        printStudent(&students[i]);
    }
    printFooter();

    return 0;
}


