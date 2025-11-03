/*
  tạo file baitaptonghop.c viết chương trình C Trình tính BMI.Tạo class BMI_Calculator.Có các thuộc tính: name, height, weight.Phương thức:

  calculate_bmi() -> tính BMI

  get_category() -> Trả về phân loại cơ thể (Gầy, Bình thường, Thừa cân, Béo phì)

  display_info() ->  in kết quả tổng hợp.Thêm docstring chuẩn cho từng hàm/class.Chèn comment giải thích các đoạn xử lý quan trọng.Sinh một đoạn giải thích tổng quát về logic hoạt động của chương trình.Tạo file “test_bmi.py” để kiểm thử class BMI_Calculator.Có ít nhất 3 test case: Người cân nặng thấp (BMI < 18.5 → Gầy), Người BMI bình thường (18.5–24.9), Người béo phì (BMI ≥ 30).Thêm menu CLI đơn giản (chọn nhập thông tin người, xem kết quả, thoát).Giữ nguyên logic, docstring, test hoạt động bình thường.Hiển thị kết quả BMI ở dạng bảng gọn gàng.

  
*/

#include <stdio.h>
#include <string.h>

/**
 * @brief Cấu trúc mô phỏng lớp BMI_Calculator.
 * name: tên người dùng
 * height: chiều cao (m)
 * weight: cân nặng (kg)
 */
typedef struct {
    char name[64];
    float height;
    float weight;
} BMI_Calculator;

/**
 * @brief Tính chỉ số BMI dựa trên height (m) và weight (kg).
 *
 * Công thức: BMI = weight / (height * height).
 * Trả về 0.0 nếu dữ liệu không hợp lệ (height <= 0 hoặc weight <= 0).
 *
 * @param calc Con trỏ tới đối tượng BMI_Calculator
 * @return float Giá trị BMI (0.0 nếu dữ liệu không hợp lệ)
 */
static float calculate_bmi(const BMI_Calculator *calc) {
    if (!calc || calc->height <= 0.0f || calc->weight <= 0.0f) return 0.0f;
    /* Tránh chia cho 0 và đảm bảo dữ liệu đầu vào hợp lệ */
    return calc->weight / (calc->height * calc->height);
}

/**
 * @brief Trả về phân loại cơ thể theo BMI.
 *
 * Ngưỡng phân loại:
 * - BMI < 18.5: Gầy
 * - 18.5 <= BMI < 25: Bình thường
 * - 25 <= BMI < 30: Thừa cân
 * - BMI >= 30: Béo phì
 *
 * @param bmi Giá trị BMI đã tính
 * @return const char* Chuỗi phân loại
 */
static const char* get_category(float bmi) {
    if (bmi < 18.5f) return "Gầy";
    if (bmi < 25.0f) return "Bình thường";
    if (bmi < 30.0f) return "Thừa cân";
    return "Béo phì";
}

/**
 * @brief In kết quả tổng hợp theo bảng: Name | Height | Weight | BMI | Category
 * @param calc Con trỏ tới đối tượng BMI_Calculator
 */
static void display_info(const BMI_Calculator *calc) {
    if (!calc) return;
    float bmi = calculate_bmi(calc);
    const char *cat = get_category(bmi);

    printf("\nKết quả BMI\n\n");
    printf("+----------------------+------------+------------+--------+------------+\n");
    printf("| %-20s | %-10s | %-10s | %-6s | %-10s |\n", "Name", "Height(m)", "Weight(kg)", "BMI", "Category");
    printf("+----------------------+------------+------------+--------+------------+\n");
    printf("| %-20s | %10.2f | %10.2f | %6.2f | %-10s |\n", calc->name, calc->height, calc->weight, bmi, cat);
    printf("+----------------------+------------+------------+--------+------------+\n\n");
}

/* Nhập chuỗi, loại bỏ newline nếu có */
static void input_line(const char *prompt, char *buf, int bufSize) {
    printf("%s", prompt);
    if (fgets(buf, bufSize, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
    } else if (bufSize > 0) {
        buf[0] = '\0';
    }
}

/* Nhập số float có kiểm tra cơ bản */
static float input_float(const char *prompt) {
    float v;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%f", &v) == 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) { /* clear stdin */ }
            return v;
        }
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Giá trị không hợp lệ. Vui lòng nhập số.\n");
    }
}

static void show_menu(void) {
    printf("\n--- BMI Calculator Menu ---\n");
    printf("1. Nhập thông tin người\n");
    printf("2. Xem kết quả\n");
    printf("3. Thoát\n");
    printf("Chọn (1-3): ");
}

int main(void) {
    BMI_Calculator user = {"", 0.0f, 0.0f};
    int choice;
    for (;;) {
        show_menu();
        if (scanf("%d", &choice) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            printf("\nLựa chọn không hợp lệ.\n");
            continue;
        }
        int c; while ((c = getchar()) != '\n' && c != EOF) {}

        if (choice == 1) {
            input_line("Nhập tên: ", user.name, (int)sizeof(user.name));
            user.height = input_float("Nhập chiều cao (m): ");
            user.weight = input_float("Nhập cân nặng (kg): ");
            if (user.height <= 0.0f || user.weight <= 0.0f) {
                printf("Dữ liệu không hợp lệ (height/weight > 0). Vui lòng nhập lại.\n");
                user.height = 0.0f; user.weight = 0.0f;
            } else {
                printf("\nĐã lưu thông tin.\n");
            }
        } else if (choice == 2) {
            if (user.name[0] == '\0' || user.height <= 0.0f || user.weight <= 0.0f) {
                printf("Chưa có dữ liệu hợp lệ. Hãy chọn (1) để nhập trước.\n");
            } else {
                display_info(&user);
            }
        } else if (choice == 3) {
            printf("Tạm biệt!\n");
            break;
        } else {
            printf("Lựa chọn không hợp lệ.\n");
        }
    }
    return 0;
}


