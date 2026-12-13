/*
 * Лабораторна робота: початкові навички роботи з C
 * Варіант 12
 * Музиченко Данило, група ІО-43
 *
 *   z1 = sin(4a) / (1 + cos(4a)) * cos(2a) / (1 + cos(2a))
 *   z2 = ctg(3*pi/2 - a)
 *
 * Обидва вирази тотожно дорівнюють tg(a), тому z1 = z2.
 */

#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define EPS 1e-12

/* z1 = sin4a/(1+cos4a) * cos2a/(1+cos2a); повертає 0, якщо знаменник = 0 */
int calc_z1(double a, double *z1)
{
    double d1 = 1.0 + cos(4.0 * a);
    double d2 = 1.0 + cos(2.0 * a);
    if (fabs(d1) < EPS || fabs(d2) < EPS)
        return 0;
    *z1 = sin(4.0 * a) / d1 * cos(2.0 * a) / d2;
    return 1;
}

/* z2 = ctg(3pi/2 - a) = cos(x)/sin(x); повертає 0, якщо sin(x) = 0 */
int calc_z2(double a, double *z2)
{
    double x = 3.0 * M_PI / 2.0 - a;
    if (fabs(sin(x)) < EPS)
        return 0;
    *z2 = cos(x) / sin(x);
    return 1;
}

int main(void)
{
    double deg, a, z1, z2;
    int ok1, ok2;

    printf("Variant 12\n");
    printf("z1 = sin(4a)/(1+cos(4a)) * cos(2a)/(1+cos(2a))\n");
    printf("z2 = ctg(3*pi/2 - a)\n\n");

    printf("Enter angle a in degrees: ");
    if (scanf("%lf", &deg) != 1) {
        printf("Error: a number was expected.\n");
        return 1;
    }

    a = deg * M_PI / 180.0;
    printf("a = %.4f deg = %.6f rad\n\n", deg, a);

    ok1 = calc_z1(a, &z1);
    ok2 = calc_z2(a, &z2);

    if (ok1) printf("z1 = %.10f\n", z1);
    else     printf("z1 is undefined for this a (division by zero)\n");

    if (ok2) printf("z2 = %.10f\n", z2);
    else     printf("z2 is undefined for this a (division by zero)\n");

    if (ok1 && ok2)
        printf("\n|z1 - z2| = %.3e  ->  %s\n", fabs(z1 - z2),
               fabs(z1 - z2) < 1e-9 ? "z1 = z2, calculation is correct"
                                    : "z1 != z2");

    printf("\nPress Enter to exit...");
    getchar(); getchar();
    return 0;
}
