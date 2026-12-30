#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define SIZE 100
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

void print_array(Employee a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%3d | ", i + 1);
        print_employee(stdout, a[i]);
    }
    printf("Всего %d\n", n);
}
int input_file(char *name, Employee a[])
{
    FILE *f = fopen(name, "r");
    if (!f) return -1;
    Employee temp[SIZE], e;
    int n = 0, r;
    while ((r = read_employee(f, &e)) == 1)
    {
        if (n == SIZE)
        {
            r = 0;
            break;
        }
        temp[n++] = e;
    }
    int ok = r == -1 && !ferror(f);
    fclose(f);
    if (!ok) return -1;
    memcpy(a, temp, n * sizeof(Employee));
    return n;
}
int output_file(char *name, Employee a[], int n)
{
    FILE *f = fopen(name, "wx");
    if (!f) return 0;
    for (int i = 0; i < n; i++)
        print_employee(f, a[i]);
    int ok = !ferror(f);
    return fclose(f) == 0 && ok;
}
int edit(Employee *e)
{
    Employee t;
    puts("Фамилия имя отчество должность пол ДД.ММ.ГГГГ");
    if (read_employee(stdin, &t) != 1)
    {
        puts("Ошибка ввода");
        return 0;
    }
    *e = t;
    return 1;
}
void remove_item(Employee a[], int n, int i)
{
    for (; i < n - 1; i++)
        a[i] = a[i + 1];
}
Employee *search(Employee a[], int n, int k, char *s)
{
    for (int i = 0; i < n; i++)
        if (matches(a[i], k, s)) return a + i;
    return NULL;
}
int key;
int compare(const void *a, const void *b)
{
    return compare_field(a, b, key);
}
void sort_array(Employee a[], int n)
{
    key = field();
    if (key) qsort(a, n, sizeof(Employee), compare);
}
int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    Employee a[SIZE];
    int n = 0, k, i;
    char file[200], s[80];
    while (1)
    {
        puts("1. Загрузить  2. Показать  3. Добавить  4. Изменить  5. Удалить");
        puts("6. Поиск  7. Сортировка  8. Сохранить  0. Выход");
        if (scanf("%d", &k) != 1 || !k) break;
        switch (k)
        {
        case 1:
            puts("Имя файла, например staff.txt");
            if (scanf("%199s", file) != 1) return 1;
            i = input_file(file, a);
            if (i < 0)
                puts("Ошибка чтения");
            else
                n = i;
            print_array(a, n);
            break;
        case 2:
            print_array(a, n);
            break;
        case 3:
            if (n == SIZE)
                puts("Массив заполнен");
            else if (edit(a + n))
                n++;
            break;
        case 4:
        case 5:
            puts("Номер записи");
            if (scanf("%d", &i) != 1) return 1;
            if (i < 1 || i > n)
                puts("Нет записи");
            else if (k == 4)
                edit(a + i - 1);
            else
            {
                remove_item(a, n, i - 1);
                n--;
            }
            break;
        case 6: {
            int j = field(), found = 0;
            puts("Значение поля");
            if (!j || scanf("%79s", s) != 1) break;
            Employee *p = a;
            while ((p = search(p, (int)(a + n - p), j, s)) != NULL)
            {
                printf("%d | ", (int)(p - a) + 1);
                print_employee(stdout, *p);
                found++;
                p++;
            }
            if (!found) puts("Не найдено");
            break;
        }
        case 7:
            sort_array(a, n);
            print_array(a, n);
            break;
        case 8:
            puts("Имя нового файла");
            if (scanf("%199s", file) != 1) return 1;
            puts(output_file(file, a, n) ? "Сохранено" : "Ошибка записи или файл уже существует");
            break;
        }
    }
    return 0;
}
