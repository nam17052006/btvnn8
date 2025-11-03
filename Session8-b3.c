/*
  từ file Session8-b1.c tạo file Session8-b3.c
  Viết hàm saveToFile lưu toàn bộ danh sách sinh viên vào students.txt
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
    printf("| %-4d | %-28s | %-3d | %-4.2f |\n", s->id, s->name, s->age, s->gpa);
}

static void printFooter(void) {
    printf("+------+------------------------------+-----+------+\n");
}

static int saveToFile(const char *filename, const Student *students, int count) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return -1;
    }

    fprintf(f, "+------+------------------------------+-----+------+\n");
    fprintf(f, "| ID   | Name                         | Age | GPA  |\n");
    fprintf(f, "+------+------------------------------+-----+------+\n");
    for (int i = 0; i < count; ++i) {
        fprintf(f, "| %-4d | %-28s | %-3d | %-4.2f |\n",
                students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fprintf(f, "+------+------------------------------+-----+------+\n");

    fclose(f);
    return 0;
}

int main(void) {
    Student students[3] = {
        {1001, "Nguyen Van A", 20, 3.50f},
        {1002, "Tran Thi B",   21, 3.80f},
        {1003, "Le Van C",     19, 3.20f}
    };

    printf("Danh sach sinh vien (in ra man hinh):\n\n");
    printHeader();
    for (int i = 0; i < 3; ++i) {
        printStudent(&students[i]);
    }
    printFooter();

    if (saveToFile("students.txt", students, 3) == 0) {
        printf("\nDa luu danh sach vao file 'students.txt'.\n");
    } else {
        printf("\nKhong the mo/ghi file 'students.txt'.\n");
    }

    return 0;
}


