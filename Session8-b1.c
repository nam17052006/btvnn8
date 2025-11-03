/*
  tạo file Session8-b1.c viết một chương trình C quản lí sinh viên.
  Tạo struct Student (id, name, age, gpa).
  Khởi tạo sẵn 3 sinh viên và in danh sách ra màn hình dưới dạng bảng
*/
#include <stdio.h>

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
    // Name column width: 30 characters, left-aligned
    printf("| %-4d | %-28s | %-3d | %-4.2f |\n", s->id, s->name, s->age, s->gpa);
}

static void printFooter(void) {
    printf("+------+------------------------------+-----+------+\n");
}

int main(void) {
    Student students[3] = {
        {1001, "Nguyen Van A", 20, 3.50f},
        {1002, "Tran Thi B",   21, 3.80f},
        {1003, "Le Van C",     19, 3.20f}
    };

    printf("Danh sach sinh vien:\n\n");
    printHeader();
    for (int i = 0; i < 3; ++i) {
        printStudent(&students[i]);
    }
    printFooter();

    return 0;
}


