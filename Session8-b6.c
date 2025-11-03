/*
  tạo file Session8-b6.c viết một chương trình C tính GPA trung bình lớp.
  Viết hàm tính GPA trung bình. Sinh 10 sinh viên giả lập với GPA khác nhau để kiểm thử.
  Viết test case: trường hợp danh sách rỗng.

  Output mong muốn:

  GPA trung bình của lớp là: 8.25
*/
#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/**
 * @brief Tính GPA trung bình của lớp.
 *
 * @param students  Mảng sinh viên (có thể NULL nếu count == 0)
 * @param count     Số lượng sinh viên
 * @param okOut     Con trỏ cờ kết quả (1 nếu có dữ liệu hợp lệ, 0 nếu danh sách rỗng)
 * @return float    GPA trung bình nếu có dữ liệu; giá trị 0.0f nếu danh sách rỗng
 */
static float calculateAverageGpa(const Student *students, int count, int *okOut) {
    if (okOut) *okOut = 0;
    if (students == NULL || count <= 0) {
        return 0.0f;
    }
    double sum = 0.0; // dùng double để hạn chế lỗi tích lũy
    for (int i = 0; i < count; ++i) {
        sum += students[i].gpa;
    }
    if (okOut) *okOut = 1;
    return (float)(sum / (double)count);
}

#ifdef RUN_TESTS
static void runEmptyListTest(void) {
    int ok;
    float avg = calculateAverageGpa(NULL, 0, &ok);
    printf("[TEST] Danh sách rỗng: %s (avg=%.2f)\n", ok == 0 && avg == 0.0f ? "PASS" : "FAIL", avg);
}
#endif

int main(void) {
    // Tạo 10 sinh viên mẫu với GPA trung bình chính xác là 8.25 (tổng 10 GPA = 82.5)
    Student students[10] = {
        {1,  "S1",  20, 7.0f},
        {2,  "S2",  20, 7.5f},
        {3,  "S3",  20, 8.0f},
        {4,  "S4",  20, 8.5f},
        {5,  "S5",  21, 9.0f},
        {6,  "S6",  21, 8.7f},
        {7,  "S7",  21, 8.3f},
        {8,  "S8",  22, 8.2f},
        {9,  "S9",  22, 9.1f},
        {10, "S10", 22, 8.2f}
    };
    int n = (int)(sizeof(students)/sizeof(students[0]));

#ifdef RUN_TESTS
    runEmptyListTest();
#endif

    int ok;
    float avg = calculateAverageGpa(students, n, &ok);

    // In theo đúng định dạng mong muốn, với dòng trống trước và sau
    printf("\nGPA trung bình của lớp là: %.2f\n\n", avg);

    return 0;
}


