/*
  tạo file Session8-b4.c
  Một chương trình thực tế cần khả năng mở lại dữ liệu đã lưu.
  Viết hàm đọc từ students.txt và lưu vào mảng Student. Sau đó in danh sách ra màn hình.
đầu ra phải như này Danh sách đọc từ file:
1 An 20 8.0
2 Bình 21 7.5
*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100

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

static void rtrim(char *s) {
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
}

// Đọc file students.txt theo đúng định dạng đã ghi ở Session8-b3.c
static int readFromFile(const char *filename, Student *students, int maxStudents) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1; // không mở được file

    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), f)) {
        if (line[0] != '|') {
            // bỏ qua dòng header/footer bắt đầu bằng '+' hoặc dòng trống
            continue;
        }

        if (count >= maxStudents) break;

        int id, age;
        float gpa;
        char nameCol[64];

        // Parse: | <id> | <name(<=28, có thể có khoảng trắng)> | <age> | <gpa> |
        // nameCol dừng ở dấu '|'
        if (sscanf(line, "| %d | %28[^|] | %d | %f |", &id, nameCol, &age, &gpa) == 4) {
            // loại bỏ khoảng trắng dư ở cuối nameCol
            rtrim(nameCol);
            students[count].id = id;
            strncpy(students[count].name, nameCol, sizeof(students[count].name) - 1);
            students[count].name[sizeof(students[count].name) - 1] = '\0';
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }

    fclose(f);
    return count;
}

int main(void) {
    Student students[MAX_STUDENTS];
    int n = readFromFile("students.txt", students, MAX_STUDENTS);
    if (n < 0) {
        printf("Khong the mo file 'students.txt'. Hay chay Session8-b3.c de tao file truoc.\n");
        return 1;
    }

    if (n == 0) {
        printf("File khong co du lieu sinh vien hop le.\n");
        return 0;
    }

    printf("Danh sách đọc từ file:\n\n");
    for (int i = 0; i < n; ++i) {
        printf("%d %s %d %.1f\n\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }

    return 0;
}


