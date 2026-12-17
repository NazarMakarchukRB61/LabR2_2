
#include <stdio.h>
#include <math.h>

/*
[Математичний рівень]
Обчислення визначеного інтеграла функції f(x) = x * e^(x^2)
чотирма чисельними методами.

[Алгоритмічний рівень]
Введення меж інтегрування, початкової кількості проміжків і похибки,
вибір методу, обчислення таблиці результатів та пошук N,
для якого |I(N) - I(N+2)| не перевищує задану похибку.

[Програмний рівень]
Введення і перевірка даних, виклик функцій чисельного інтегрування,
обчислення різниці результатів та виведення таблиці.
*/
int main()
{
    /**
     * @brief Обчислює значення підінтегральної функції.
     * @param x Значення аргументу.
     * @return Значення функції f(x).
     */
    double integrand_expression(double x);

    /**
     * @brief Обчислює інтеграл методом лівих прямокутників.
     * @param a Ліва межа інтегрування.
     * @param b Права межа інтегрування.
     * @param n Кількість проміжків.
     * @return Наближене значення інтеграла.
     */
    double left_rectangles(double a, double b, int n);

    /**
     * @brief Обчислює інтеграл методом правих прямокутників.
     * @param a Ліва межа інтегрування.
     * @param b Права межа інтегрування.
     * @param n Кількість проміжків.
     * @return Наближене значення інтеграла.
     */
    double right_rectangles(double a, double b, int n);

    /**
     * @brief Обчислює інтеграл методом трапецій.
     * @param a Ліва межа інтегрування.
     * @param b Права межа інтегрування.
     * @param n Кількість проміжків.
     * @return Наближене значення інтеграла.
     */
    double trapezoids(double a, double b, int n);

    /**
     * @brief Обчислює інтеграл методом Сімпсона.
     * @param a Ліва межа інтегрування.
     * @param b Права межа інтегрування.
     * @param n Парна кількість проміжків.
     * @return Наближене значення інтеграла.
     */
    double simpson(double a, double b, int n);

    double a, b, epsilon;
    double i1 = 0.0, i2 = 0.0, delta = 0.0;
    int n, method, found = 0;

    printf("Variant 9: f(x) = x * exp(x^2)\n");

    printf("Enter left boundary a: ");
    if (scanf("%lf", &a) != 1) return 1;

    printf("Enter right boundary b: ");
    if (scanf("%lf", &b) != 1) return 1;

    if (a >= b)
    {
        printf("Incorrect integration interval.\n");
        return 1;
    }

    printf("Enter initial number of intervals n: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 1000000)
    {
        printf("Incorrect number of intervals.\n");
        return 1;
    }

    printf("Enter epsilon (0.00001 - 0.001): ");
    if (scanf("%lf", &epsilon) != 1 ||
        epsilon < 0.00001 || epsilon > 0.001)
    {
        printf("Incorrect epsilon.\n");
        return 1;
    }

    printf("\nChoose integration method:\n");
    printf("1 - Left rectangles\n");
    printf("2 - Right rectangles\n");
    printf("3 - Trapezoids\n");
    printf("4 - Simpson\n");
    printf("Your choice: ");

    if (scanf("%d", &method) != 1 || method < 1 || method > 4)
    {
        printf("Incorrect method.\n");
        return 1;
    }

    if (method == 4 && n % 2 != 0)
    {
        printf("For Simpson method, n must be even.\n");
        return 1;
    }

    printf("\nInitial data: a = %.6f, b = %.6f, n = %d, epsilon = %.8f\n",
           a, b, n, epsilon);

    printf("\nIntegral values for different numbers of intervals:\n");
    printf("%8s %18s %18s %18s %18s\n",
           "n", "Left rectangles", "Right rectangles",
           "Trapezoids", "Simpson");

    // Обчислення інтеграла всіма методами для різних n.
    printf("%8d %18.8f %18.8f %18.8f %18.8f\n",
           10, left_rectangles(a, b, 10),
           right_rectangles(a, b, 10),
           trapezoids(a, b, 10), simpson(a, b, 10));

    printf("%8d %18.8f %18.8f %18.8f %18.8f\n",
           100, left_rectangles(a, b, 100),
           right_rectangles(a, b, 100),
           trapezoids(a, b, 100), simpson(a, b, 100));

    printf("%8d %18.8f %18.8f %18.8f %18.8f\n",
           1000, left_rectangles(a, b, 1000),
           right_rectangles(a, b, 1000),
           trapezoids(a, b, 1000), simpson(a, b, 1000));

    printf("%8d %18.8f %18.8f %18.8f %18.8f\n",
           10000, left_rectangles(a, b, 10000),
           right_rectangles(a, b, 10000),
           trapezoids(a, b, 10000), simpson(a, b, 10000));

    // Пошук кількості проміжків за заданою похибкою.
    while (n <= 999998)
    {
        if (method == 1)
        {
            i1 = left_rectangles(a, b, n);
            i2 = left_rectangles(a, b, n + 2);
        }
        else if (method == 2)
        {
            i1 = right_rectangles(a, b, n);
            i2 = right_rectangles(a, b, n + 2);
        }
        else if (method == 3)
        {
            i1 = trapezoids(a, b, n);
            i2 = trapezoids(a, b, n + 2);
        }
        else
        {
            i1 = simpson(a, b, n);
            i2 = simpson(a, b, n + 2);
        }

        delta = fabs(i1 - i2);

        if (delta <= epsilon)
        {
            found = 1;
            break;
        }

        n += 2;
    }

    if (found == 0)
    {
        printf("Required accuracy was not reached.\n");
        return 1;
    }

    printf("\nRequired number of intervals N = %d\n", n);
    printf("I(N) = %.10f\n", i1);
    printf("I(N+2) = %.10f\n", i2);
    printf("Delta = %.10f\n", delta);

    return 0;
}

// Обчислення значення підінтегральної функції.
double integrand_expression(double x)
{
    return x * exp(x * x);
}

// Обчислення інтеграла методом лівих прямокутників.
double left_rectangles(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0.0;
    int i;

    for (i = 0; i < n; i++)
        sum += integrand_expression(a + i * h);

    return h * sum;
}

// Обчислення інтеграла методом правих прямокутників.
double right_rectangles(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0.0;
    int i;

    for (i = 1; i <= n; i++)
        sum += integrand_expression(a + i * h);

    return h * sum;
}

// Обчислення інтеграла методом правих прямокутників.
double trapezoids(double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = (integrand_expression(a) +
                  integrand_expression(b)) / 2.0;
    int i;

    for (i = 1; i < n; i++)
        sum += integrand_expression(a + i * h);

    return h * sum;
}

// Обчислення інтеграла методом парабол (Сімпсона).
double simpson(double a, double b, int n)
{
    double h = (b - a) / n;
    double odd = 0.0;
    double even = 0.0;
    int i;

    for (i = 1; i < n; i++)
    {
        if (i % 2 != 0)
            odd += integrand_expression(a + i * h);
        else
            even += integrand_expression(a + i * h);
    }

    return h / 3.0 * (integrand_expression(a) +
                      integrand_expression(b) +
                      4.0 * odd + 2.0 * even);
}
