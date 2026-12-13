/*
 * Лабораторна робота: зв'язаний список у C
 * Серія книг про Гаррі Поттера
 * Музиченко Данило, група ІО-43
 *
 * Інформація про кожну книгу зберігається у вузлі однозв'язного списку:
 * назва, ціна, кількість сторінок, мова, вага, рік видання.
 * Кількість сторінок і рік — за першими британськими виданнями (Bloomsbury);
 * ціна і вага — орієнтовні, для англомовного видання у м'якій обкладинці.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book {
    char   title[64];     /* назва книги        */
    double price;         /* ціна, USD          */
    int    pages;         /* кількість сторінок */
    char   language[20];  /* мова               */
    int    weight;        /* вага, г            */
    int    year;          /* рік видання        */
    struct Book *next;    /* наступний вузол    */
} Book;

/* Створює новий вузол списку */
Book *create_book(const char *title, double price, int pages,
                  const char *language, int weight, int year)
{
    Book *b = (Book *)malloc(sizeof(Book));
    if (b == NULL) {
        printf("Error: not enough memory\n");
        exit(1);
    }
    strncpy(b->title, title, sizeof(b->title) - 1);
    b->title[sizeof(b->title) - 1] = '\0';
    strncpy(b->language, language, sizeof(b->language) - 1);
    b->language[sizeof(b->language) - 1] = '\0';
    b->price  = price;
    b->pages  = pages;
    b->weight = weight;
    b->year   = year;
    b->next   = NULL;
    return b;
}

/* Додає вузол у кінець списку */
void append_book(Book **head, Book *b)
{
    Book *cur;
    if (*head == NULL) {
        *head = b;
        return;
    }
    cur = *head;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = b;
}

/* Виводить усі елементи списку у вигляді таблиці */
void print_books(const Book *head)
{
    const Book *cur = head;
    int n = 1;

    printf("+----+-------------------------------------------+---------+-------+----------+--------+------+\n");
    printf("| No | Title                                     | Price $ | Pages | Language | Weight | Year |\n");
    printf("+----+-------------------------------------------+---------+-------+----------+--------+------+\n");
    while (cur != NULL) {
        printf("| %2d | %-41s | %7.2f | %5d | %-8s | %4d g | %4d |\n",
               n++, cur->title, cur->price, cur->pages,
               cur->language, cur->weight, cur->year);
        cur = cur->next;
    }
    printf("+----+-------------------------------------------+---------+-------+----------+--------+------+\n");
}

/* Підсумки по всьому списку */
void print_summary(const Book *head)
{
    const Book *cur = head;
    int count = 0, pages = 0, weight = 0;
    double price = 0.0;

    while (cur != NULL) {
        count++;
        pages  += cur->pages;
        weight += cur->weight;
        price  += cur->price;
        cur = cur->next;
    }
    printf("Books in the list: %d\n", count);
    printf("Total pages:       %d\n", pages);
    printf("Total weight:      %.2f kg\n", weight / 1000.0);
    printf("Total price:       $%.2f\n", price);
}

/* Звільняє пам'ять, виділену під список */
void free_books(Book *head)
{
    while (head != NULL) {
        Book *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    Book *list = NULL;

    append_book(&list, create_book("Harry Potter and the Philosopher's Stone",   10.99, 223, "English", 340, 1997));
    append_book(&list, create_book("Harry Potter and the Chamber of Secrets",    10.99, 251, "English", 370, 1998));
    append_book(&list, create_book("Harry Potter and the Prisoner of Azkaban",   12.99, 317, "English", 450, 1999));
    append_book(&list, create_book("Harry Potter and the Goblet of Fire",        14.99, 636, "English", 790, 2000));
    append_book(&list, create_book("Harry Potter and the Order of the Phoenix",  15.99, 766, "English", 940, 2003));
    append_book(&list, create_book("Harry Potter and the Half-Blood Prince",     14.99, 607, "English", 760, 2005));
    append_book(&list, create_book("Harry Potter and the Deathly Hallows",       14.99, 607, "English", 780, 2007));

    printf("Harry Potter book series (linked list)\n\n");
    print_books(list);
    printf("\n");
    print_summary(list);

    free_books(list);

    printf("\nPress Enter to exit...");
    getchar();
    return 0;
}
