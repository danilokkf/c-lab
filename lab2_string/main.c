/*
 * Лабораторна робота: обробка рядків у C
 * Варіант 12 — видалення символа з рядка
 * Музиченко Данило, група ІО-43
 *
 * Користувач вводить рядок і символ; програма видаляє з рядка
 * всі входження цього символа. Обробка виконується вручну, без
 * бібліотечних функцій для роботи з рядками (strlen, strchr тощо).
 * Працює з символами першої половини таблиці ASCII (0..127).
 */

#include <stdio.h>

#define MAX_LEN 256

/* Читає рядок з клавіатури, прибирає символ нового рядка.
   Повертає довжину рядка або -1 при помилці введення. */
int read_line(char *buf, int size)
{
    int c, len = 0;
    while ((c = getchar()) != EOF && c != '\n') {
        if (c == '\r')
            continue;
        if (len < size - 1)
            buf[len++] = (char)c;
    }
    buf[len] = '\0';
    if (c == EOF && len == 0)
        return -1;
    return len;
}

/* Видаляє всі входження символа ch з рядка str (на місці).
   Повертає кількість видалених символів. */
int remove_char(char *str, char ch)
{
    int read = 0, write = 0, removed = 0;
    while (str[read] != '\0') {
        if (str[read] == ch)
            removed++;
        else
            str[write++] = str[read];
        read++;
    }
    str[write] = '\0';
    return removed;
}

/* Перевіряє, що всі символи рядка належать до ASCII 0..127 */
int is_ascii(const char *str)
{
    int i;
    for (i = 0; str[i] != '\0'; i++)
        if ((unsigned char)str[i] > 127)
            return 0;
    return 1;
}

int main(void)
{
    char str[MAX_LEN];
    char sym[MAX_LEN];
    int removed;

    printf("Variant 12: remove a character from a string\n\n");

    printf("Enter a string: ");
    if (read_line(str, MAX_LEN) < 0) {
        printf("Error: no input.\n");
        return 1;
    }
    if (!is_ascii(str)) {
        printf("Error: only English letters, digits and ASCII symbols are supported.\n");
        return 1;
    }

    printf("Enter a character to remove: ");
    if (read_line(sym, MAX_LEN) < 1) {
        printf("Error: no character entered.\n");
        return 1;
    }
    if (!is_ascii(sym)) {
        printf("Error: only ASCII characters are supported.\n");
        return 1;
    }
    if (sym[1] != '\0')
        printf("(more than one character entered, using the first one: '%c')\n", sym[0]);

    printf("\nOriginal string: \"%s\"\n", str);
    removed = remove_char(str, sym[0]);
    printf("Character '%c' (ASCII code %d) removed %d time(s)\n",
           sym[0], sym[0], removed);
    printf("Result string:   \"%s\"\n", str);

    printf("\nPress Enter to exit...");
    getchar();
    return 0;
}
