#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "list.h"
void initlist(List *head)
{
    *head = NULL;
}
bool isempty(List *head)
{
    return *head == NULL;
}
int length(List head)
{
    int n = 0;
    while (head)
    {
        head = head->next;
        n++;
    }
    return n;
}
List getitem(List head, int val)
{
    while (head && head->number != val)
        head = head->next;
    return head;
}
List getname(List head, const char *s)
{
    while (head && strcmp(head->name, s))
        head = head->next;
    return head;
}
List *endlist(List *p)
{
    while (*p)
        p = &(*p)->next;
    return p;
}
List add(List *p, int x, const char *s)
{
    List t = calloc(1, sizeof *t);
    if (!t)
    {
        puts("Недостаточно памяти");
        exit(1);
    }
    t->number = x;
    snprintf(t->name, sizeof t->name, "%s", s);
    t->next = *p;
    *p = t;
    return t;
}
void insertfront(List *head, int val)
{
    add(head, val, "");
}
void insertback(List *head, int val)
{
    insertfront(endlist(head), val);
}
void frontname(List *head, const char *s)
{
    add(head, 0, s);
}
void backname(List *head, const char *s)
{
    frontname(endlist(head), s);
}
void destroyItem(List *p, List node)
{
    if (!node) return;
    while (*p && *p != node)
        p = &(*p)->next;
    if (*p)
    {
        *p = node->next;
        free(node);
    }
}
void clear_list(List *head)
{
    while (!isempty(head))
        destroyItem(head, *head);
}
void numbers(List p)
{
    printf("Элементов %d: ", length(p));
    for (; p; p = p->next)
        printf("%d ", p->number);
    puts("");
}
void simple(void)
{
    List head;
    initlist(&head);
    for (int i = 0; i < 7; i++)
        insertback(&head, rand() % 41 - 20);
    int k;
    do
    {
        puts("До вставки");
        numbers(head);
        for (List p = head; p; p = p->next)
            if (p->number < 0) insertfront(&p->next, 10);
        puts("После вставки");
        numbers(head);
        puts("1. Повторить  0. Назад");
    } while (scanf("%d", &k) == 1 && k == 1);
    clear_list(&head);
}
void show(List p)
{
    int i = 1;
    if (!p) puts("Список пуст");
    for (; p; p = p->next)
        printf("%d. %s — %s\n", i++, p->name, p->author);
}
void books(void)
{
    List head;
    initlist(&head);
    int k;
    char title[80], author[100];
    while (1)
    {
        puts("1. Добавить книгу  2. Удалить по названию  3. Список  0. Назад");
        if (scanf("%d", &k) != 1 || !k) break;
        show(head);
        if (k != 1 && k != 2) continue;
        puts("Название");
        if (scanf(" %79[^\n]", title) != 1) break;
        if (k == 1)
        {
            puts("Автор");
            if (scanf(" %99[^\n]", author) != 1) break;
            List t = add(endlist(&head), 0, title);
            strcpy(t->author, author);
        }
        else
        {
            List p = getname(head, title);
            if (!p)
                puts("Не найдено");
            else
                destroyItem(&head, p);
        }
        show(head);
    }
    clear_list(&head);
}
typedef struct
{
    char last[50], name[50], middle[50], job[80], sex[20];
    int d, m, y;
} Employee;

int read_employee(FILE *f, Employee *e)
{
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int r = fscanf(f, "%49s%49s%49s%79s%19s%d.%d.%d", e->last, e->name, e->middle, e->job, e->sex,
                   &e->d, &e->m, &e->y);
    if (r == EOF) return -1;
    if (r != 8 || e->m < 1 || e->m > 12 || e->y < 1 || e->y > 9999) return 0;
    int y = e->y;
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) days[2]++;
    return e->d >= 1 && e->d <= days[e->m];
}
void print_employee(FILE *f, Employee e)
{
    fprintf(f, "%s %s %s %s %s %02d.%02d.%04d\n", e.last, e.name, e.middle, e.job, e.sex, e.d, e.m,
            e.y);
}
int field(void)
{
    int k;
    puts("1. Фамилия  2. Имя  3. Отчество  4. Должность  5. Пол  6. Дата приёма");
    if (scanf("%d", &k) != 1 || k < 1 || k > 6) return 0;
    return k;
}
const char *value(const Employee *e, int k)
{
    switch (k)
    {
    case 1:
        return e->last;
    case 2:
        return e->name;
    case 3:
        return e->middle;
    case 4:
        return e->job;
    default:
        return e->sex;
    }
}
int date(Employee e)
{
    return e.y * 10000 + e.m * 100 + e.d;
}
int matches(Employee e, int k, char *s)
{
    if (k != 6) return strcmp(value(&e, k), s) == 0;
    char buf[20];
    sprintf(buf, "%02d.%02d.%04d", e.d, e.m, e.y);
    return strcmp(buf, s) == 0;
}
int compare_field(const Employee *a, const Employee *b, int k)
{
    if (k == 6) return date(*a) - date(*b);
    return strcmp(value(a, k), value(b, k));
}
typedef struct Worker
{
    Employee e;
    struct Worker *next;
} Worker;
Worker *merge(Worker *a, Worker *b, int k)
{
    Worker start = {0}, *tail = &start;
    while (a && b)
    {
        if (compare_field(&a->e, &b->e, k) <= 0)
        {
            tail->next = a;
            a = a->next;
        }
        else
        {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    return start.next;
}
Worker *sort(Worker *a, int k)
{
    if (!a || !a->next) return a;
    Worker *p = a, *q = a->next;
    while (q && q->next)
    {
        p = p->next;
        q = q->next->next;
    }
    Worker *b = p->next;
    p->next = NULL;
    return merge(sort(a, k), sort(b, k), k);
}
void staff(void)
{
    FILE *f = fopen("staff.txt", "r");
    if (!f)
    {
        puts("Нет файла staff.txt");
        return;
    }
    Employee a[100];
    int n = 0;
    while (n < 100 && read_employee(f, a + n) == 1)
        n++;
    fclose(f);
    Worker *head = NULL;
    while (n)
    {
        Worker *p = malloc(sizeof *p);
        if (!p)
        {
            puts("Ошибка памяти");
            break;
        }
        p->e = a[--n];
        p->next = head;
        head = p;
    }
    int k;
    while (1)
    {
        for (Worker *p = head; p; p = p->next)
            print_employee(stdout, p->e);
        puts("1. Поиск  2. Сортировка слиянием  0. Назад");
        if (scanf("%d", &k) != 1 || !k) break;
        int j = field();
        if (!j) continue;
        if (k == 2)
            head = sort(head, j);
        else
        {
            char s[80];
            int count = 0;
            puts("Значение поля");
            if (scanf("%79s", s) != 1) break;
            for (Worker *p = head; p; p = p->next)
                if (matches(p->e, j, s))
                {
                    print_employee(stdout, p->e);
                    count++;
                }
            printf("Найдено %d\n", count);
        }
    }
    while (head)
    {
        Worker *p = head;
        head = head->next;
        free(p);
    }
}
int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(NULL));
    int k;
    while (1)
    {
        puts("1. Числа  2. Прочитанные книги  3. Сотрудники  0. Выход");
        if (scanf("%d", &k) != 1 || !k) break;
        switch (k)
        {
        case 1:
            simple();
            break;
        case 2:
            books();
            break;
        case 3:
            staff();
            break;
        }
    }
    return 0;
}
