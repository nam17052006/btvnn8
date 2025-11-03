/*
  tạo file Session8-b5.c viết một chương trình C có chức năng tra cứu sinh viên.
  Viết hàm nhập ID cần tìm, In thông tin nếu tìm thấy, ngược lại báo "Không tìm thấy".
  sinh docstring cho hàm tìm kiếm.

  Test cases (có thể bật bằng cách biên dịch với -DRUN_TESTS):
  - ID tồn tại: 2 -> Tìm thấy
  - ID không tồn tại: 999 -> Không tìm thấy
  - ID âm: -5 -> Không tìm thấy

  Ví dụ I/O
  Input:
  Nhập ID cần tìm: 2

  Output:
  Kết quả tìm kiếm:
  ID: 2, Name: Bình, Age: 21, GPA: 7.5
*/
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * @brief Tìm sinh viên theo ID trong mảng.
 *
 * Hàm duyệt tuyến tính mảng sinh viên và trả về bản ghi đầu tiên
 * có trường id trùng với id cần tìm.
 *
 * @param students  Con trỏ tới mảng các Student
 * @param count     Số lượng phần tử trong mảng
 * @param targetId  ID cần tìm
 * @param resultOut Nếu tìm thấy, thông tin sinh viên sẽ được sao chép vào đây
 * @return int      1 nếu tìm thấy, 0 nếu không tìm thấy hoặc tham số không hợp lệ
 */
static int findStudentById(const Student *students, int count, int targetId, Student *resultOut) {
    if (students == NULL || count <= 0 || resultOut == NULL) return 0;
    for (int i = 0; i < count; ++i) {
        if (students[i].id == targetId) {
            *resultOut = students[i];
            return 1;
        }
    }
    return 0;
}

#ifdef RUN_TESTS
static void runTests(void) {
    Student students[] = {
        {1, "An",   20, 8.0f},
        {2, "Bình", 21, 7.5f},
        {3, "Cường",19, 6.8f}
    };
    int n = (int)(sizeof(students)/sizeof(students[0]));

    Student out;
    int ok1 = findStudentById(students, n, 2, &out);
    printf("[TEST] ID tồn tại (2): %s\n", ok1 && out.id == 2 ? "PASS" : "FAIL");

    int ok2 = findStudentById(students, n, 999, &out);
    printf("[TEST] ID không tồn tại (999): %s\n", !ok2 ? "PASS" : "FAIL");

    int ok3 = findStudentById(students, n, -5, &out);
    printf("[TEST] ID âm (-5): %s\n", !ok3 ? "PASS" : "FAIL");
}
#endif

int main(void) {
    // Khởi tạo dữ liệu mẫu khớp ví dụ mong muốn
    Student students[] = {
        {1, "An",   20, 8.0f},
        {2, "Bình", 21, 7.5f},
        {3, "Cường",19, 6.8f}
    };
    int count = (int)(sizeof(students)/sizeof(students[0]));

#ifdef RUN_TESTS
    runTests();
    printf("\n");
#endif

    int id;
    printf("Nhập ID cần tìm: ");
    if (scanf("%d", &id) != 1) {
        printf("\nKết quả tìm kiếm:\nKhông tìm thấy\n");
        return 0;
    }

    Student found;
    if (findStudentById(students, count, id, &found)) {
        printf("\nKết quả tìm kiếm:\n");
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", found.id, found.name, found.age, found.gpa);
    } else {
        printf("\nKết quả tìm kiếm:\nKhông tìm thấy\n");
    }

    return 0;
}


