#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

#ifdef _WIN32
#include <windows.h>
#endif

struct Employee
{
    int number;       // Табельный номер
    char job[150];    // Должность
    double salary;    // Зарплата
    int years;        // Стаж в полных годах
};

Employee *a = NULL;
int n = 0;            // Сколько сотрудников записано
int size = 0;         // Сколько мест выделено в массиве

// Читаем всю строку, так как в должности могут быть пробелы.
void readLine(const char *message, char s[])
{
    while (1)
    {
        printf("%s", message);
        if (fgets(s, 150, stdin) == NULL)
        {
            free(a);
            exit(0);
        }

        if (strchr(s, '\n') == NULL && !feof(stdin))
        {
            int c = getchar();
            while (c != '\n' && c != EOF)
                c = getchar();
            printf("Слишком длинная строка.\n");
            continue;
        }

        s[strcspn(s, "\r\n")] = '\0';
        if (s[strspn(s, " \t")] != '\0')
            return;
        printf("Строка не должна быть пустой.\n");
    }
}

int readInt(const char *message, int minValue, int maxValue)
{
    char s[150], *end;
    while (1)
    {
        readLine(message, s);
        errno = 0;
        long value = strtol(s, &end, 10);
        if (errno == 0 && *end == '\0' && value >= minValue && value <= maxValue)
            return (int)value;
        printf("Введите целое число от %d до %d.\n", minValue, maxValue);
    }
}

double readSalary()
{
    char s[150], *end;
    while (1)
    {
        readLine("Зарплата в рублях: ", s);
        char *comma = strchr(s, ',');
        if (comma != NULL)
            *comma = '.';

        double value = strtod(s, &end);
        if (*end == '\0' && value >= 0 && value <= 1000000000)
            return value;
        printf("Введите зарплату от 0 до 1 000 000 000.\n");
    }
}

// При создании массива a равно NULL, поэтому realloc работает как malloc.
int resizeArray(int newSize)
{
    Employee *temp = (Employee *)realloc(a, newSize * sizeof(Employee));
    if (temp == NULL)
    {
        printf("Недостаточно памяти.\n");
        return 0;
    }
    a = temp;
    size = newSize;
    return 1;
}

int findNumber(int number)
{
    for (int i = 0; i < n; i++)
        if (a[i].number == number)
            return i;
    return -1;
}

void inputEmployee(int i)
{
    int number = readInt("Табельный номер: ", 1, INT_MAX);
    int index = findNumber(number);

    // При редактировании можно оставить старый номер.
    while (index != -1 && index != i)
    {
        printf("Этот номер уже занят.\n");
        number = readInt("Табельный номер: ", 1, INT_MAX);
        index = findNumber(number);
    }

    a[i].number = number;
    readLine("Должность: ", a[i].job);
    a[i].salary = readSalary();
    a[i].years = readInt("Стаж в полных годах: ", 0, 100);
}

void showEmployee(int i)
{
    printf("%d. Таб. № %d | %s | %.2f руб. | Стаж (лет) %d\n",
           i + 1, a[i].number, a[i].job, a[i].salary, a[i].years);
}

void deleteEmployee(int i)
{
    // Сдвигаем всех следующих сотрудников на одно место влево.
    for (int j = i; j < n - 1; j++)
        a[j] = a[j + 1];
    n--;
    printf("Запись удалена.\n");
}

void sortEmployees()
{
    int key = readInt("1 - табельный номер, 2 - зарплата, 3 - стаж: ", 1, 3);

    // Сортировка пузырьком по возрастанию.
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if ((key == 1 && a[j].number > a[j + 1].number) ||
                (key == 2 && a[j].salary > a[j + 1].salary) ||
                (key == 3 && a[j].years > a[j + 1].years))
            {
                Employee temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
    printf("Список отсортирован.\n");
}

void searchEmployees()
{
    int key = readInt("1 - по табельному номеру, 2 - по должности: ", 1, 2);
    if (key == 1)
    {
        int i = findNumber(readInt("Табельный номер: ", 1, INT_MAX));
        if (i == -1)
            printf("Сотрудник не найден.\n");
        else
            showEmployee(i);
    }
    else
    {
        char job[150];
        readLine("Должность или часть названия: ", job);
        int found = 0;
        for (int i = 0; i < n; i++)
        {
            if (strstr(a[i].job, job) != NULL)
            {
                showEmployee(i);
                found++;
            }
        }
        printf("Найдено сотрудников: %d\n", found);
    }
}

void statistics()
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += a[i].salary;

    printf("Всего сотрудников: %d\n", n);
    printf("Сумма зарплат: %.2f руб.\n", sum);
    printf("Средняя зарплата: %.2f руб.\n", sum / n);

    for (int i = 0; i < n; i++)
    {
        // Пропускаем должности, которые уже посчитали.
        int j = 0;
        while (j < i && strcmp(a[j].job, a[i].job) != 0)
            j++;
        if (j < i)
            continue;

        int count = 0;
        sum = 0;
        for (j = i; j < n; j++)
        {
            if (strcmp(a[j].job, a[i].job) == 0)
            {
                count++;
                sum += a[j].salary;
            }
        }
        printf("%s | Сотрудников: %d | Средняя зарплата: %.2f руб.\n",
               a[i].job, count, sum / count);
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    while (1)
    {
        printf("\n--- Учет сотрудников ---\n");
        printf("Занято мест: %d из %d\n", n, size);
        printf("1. Создать массив\n");
        printf("2. Добавить сотрудника\n");
        printf("3. Удалить по порядковому номеру\n");
        printf("4. Удалить по табельному номеру\n");
        printf("5. Изменить запись по порядковому номеру\n");
        printf("6. Показать всех сотрудников\n");
        printf("7. Сортировка\n");
        printf("8. Поиск\n");
        printf("9. Статистика\n");
        printf("10. Очистить массив\n");
        printf("11. Изменить размер массива\n");
        printf("12. Удалить массив\n");
        printf("0. Выход\n");

        int choice = readInt("Ваш выбор: ", 0, 12);
        if (choice == 0)
            break;

        if (a == NULL && choice != 1)
        {
            printf("Сначала создайте массив (пункт 1).\n");
            continue;
        }
        if (n == 0 && choice >= 3 && choice <= 9)
        {
            printf("Массив пуст.\n");
            continue;
        }

        int i, newSize;
        switch (choice)
        {
            case 1:
                if (a != NULL)
                    printf("Массив уже создан.\n");
                else
                    resizeArray(readInt("Количество мест: ", 1, 1000000));
                break;

            case 2:
                if (n == size && !resizeArray(size + 1))
                    break;
                inputEmployee(n);
                n++;
                break;

            case 3:
                i = readInt("Порядковый номер: ", 1, n) - 1;
                deleteEmployee(i);
                break;

            case 4:
                i = findNumber(readInt("Табельный номер: ", 1, INT_MAX));
                if (i == -1)
                    printf("Сотрудник не найден.\n");
                else
                    deleteEmployee(i);
                break;

            case 5:
                i = readInt("Порядковый номер: ", 1, n) - 1;
                showEmployee(i);
                inputEmployee(i);
                break;

            case 6:
                for (i = 0; i < n; i++)
                    showEmployee(i);
                break;

            case 7:
                sortEmployees();
                break;

            case 8:
                searchEmployees();
                break;

            case 9:
                statistics();
                break;

            case 10:
                n = 0;  // Память остается выделенной.
                printf("Массив очищен.\n");
                break;

            case 11:
                newSize = readInt("Новое количество мест: ", 1, 1000000);
                if (newSize < n)
                    printf("Размер не может быть меньше числа сотрудников.\n");
                else
                    resizeArray(newSize);
                break;

            case 12:
                free(a);
                a = NULL;
                n = 0;
                size = 0;
                printf("Массив удален.\n");
                break;
        }
    }

    free(a);
    return 0;
}
