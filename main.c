#include <stdio.h>
#include <math.h>
#include <conio.h>

// Функція для 1-го варіанта: f(x) = x^4 - 5x^3 - 0.25x^2 + 2
double f(double x) {
    return pow(x, 4) - 5 * pow(x, 3) - 0.25 * pow(x, 2) + 2;
}

int main() {
    int variant;
    double X1, X2, delta;
    unsigned int N;

    // Вибір варіанта введення даних + Перевірка правильності
    do {
        printf("Oberit variant vvedennya (1 abo 2): ");
        scanf("%d", &variant);
        if (variant != 1 && variant != 2) {
            printf("Pomylka! Vvedit 1 abo 2.\n");
        }
    } while (variant != 1 && variant != 2);

    // Введення початкових даних
    printf("Vvedit X1: ");
    scanf("%lf", &X1);
    printf("Vvedit X2: ");
    scanf("%lf", &X2);

    if (variant == 1) {
        printf("Vvedit kilkist tochok N: ");
        scanf("%u", &N);
        delta = (X2 - X1) / (N - 1); // Розрахунок кроку
    } else {
        printf("Vvedit krok delta: ");
        scanf("%lf", &delta);
        N = (X2 - X1) / delta + 1;   // Розрахунок кількості точок
    }

    // Виведення введених даних та шапки таблиці
    printf("\nX1=%.2lf, X2=%.2lf, delta=%.2lf\n", X1, X2, delta);
    printf("************************************\n");
    printf("*    N     *     X      *   F(X)   *\n");
    printf("************************************\n");
    printf("+----------+------------+----------+\n");

    double x = X1;
    double prev_x = x, prev_y = f(x);

    // Масив для збереження діапазонів зміни знаку
    double zmina_x1[100], zmina_x2[100];
    int k = 0;

    // Побудова таблиці
    for (unsigned int i = 1; i <= N; i++) {
        double y = f(x);

        // Перевірка, чи змінився знак функції порівняно з попереднім кроком
        if (i > 1 && prev_y * y < 0) {
            zmina_x1[k] = prev_x;
            zmina_x2[k] = x;
            k++;
        }
        prev_x = x;
        prev_y = y;

        // Виведення рядка таблиці
        printf("|%10u|%12.2lf|%10.2lf|\n", i, x, y);
        printf("+----------+------------+----------+\n");

        // 4, 5, 6, 7. Зупинка кожні 9 рядків
        if (i % 9 == 0 && i < N) {
            if (i == 9) {
                // На першому екрані виводиться повідомлення
                printf("Press Any Key to Continue ...");
                getch(); // Чекаємо натискання
                // Повертання на початок рядка (\r) і затирання напису пробілами
                printf("\r                             \r");
            } else {
                // На наступних екранах повідомлення НЕ виводиться
                getch();
            }
        }

        x = x + delta; // Перехід до наступного X
    }

    // Виведення діапазонів зміни знаку після таблиці
    printf("\nDiapazony zminy znaku funktsiyi:\n");
    if (k == 0) {
        printf("Funktsiya znak ne zminyuvala.\n");
    } else {
        for (int j = 0; j < k; j++) {
            printf("Vid %.2lf do %.2lf\n", zmina_x1[j], zmina_x2[j]);
        }
    }

    return 0;
}
