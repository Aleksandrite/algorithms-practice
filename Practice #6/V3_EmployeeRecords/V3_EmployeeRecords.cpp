#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

const int MAX_NUMBER = 2147483647;
const int MIN_NUMBER = 1;
const double MAX_SALARY = 1000000000;
const double MIN_SALARY = 1;
const int MAX_YEAR = 100;
const int MIN_YEAR = 0;
const int STRING_LENGTH = 150;

const int SORT_BY_NUMBER = 1;
const int SORT_BY_SALARY = 2;
const int SORT_BY_YEAR = 3;

const int SEARCH_BY_NUMBER = 1;
const int SEARCH_BY_JOB = 2;

const char END_OF_TEXT = '\0';
const char ENTER = '\n';
const int NOT_FOUND = -1;

int *numbers = NULL;
char (*jobs)[STRING_LENGTH] = NULL;
double *salaries = NULL;
int *years = NULL;

int element_count = 0;
int array_size = 0;

void releaseMemory(int *numbers, 
                    char (*jobs)[STRING_LENGTH],
                    double *salaries,
                    int *years) {

    free(numbers);
    free(jobs);
    free(salaries);
    free(years);
}

void freeArrays() {
    
    releaseMemory(numbers, jobs, salaries, years);

    numbers = NULL;
    jobs = NULL;
    salaries = NULL;
    years = NULL;

    element_count = 0;
    array_size = 0;
}

int getStrLen(const char str[]) {

    int i = 0;
    while (str[i] != END_OF_TEXT)
        i++;
    
    return i;
}

bool tryCopyStr(char destination[], const char source[]) {

    int sourceLength = getStrLen(source);

    if (sourceLength >= STRING_LENGTH)
        return false;

    for (int i = 0; i < sourceLength; i++)
        destination[i] = source[i];

    destination[sourceLength] = END_OF_TEXT;

    return true;
}

void readLine(const char *message, char str[]) {

    while (true) {
        
        printf("%s", message);

        if (fgets(str, STRING_LENGTH, stdin) == NULL) {
            freeArrays();
            exit(0);
        }

        int length = getStrLen(str);

        bool strHasEnter = (length > 0 && str[length - 1] == ENTER);

        if (!strHasEnter && !feof(stdin)) {
            int character = getchar();

            while (character != ENTER && character != EOF)
                character = getchar();

            printf("! Слишком длинная строка.\n");
            continue;
        }

        if (strHasEnter)
            str[length - 1] = END_OF_TEXT;

        int i = 0;

        while (str[i] == ' ' || str[i] == '\t')
            i++;

        bool strIsEmpty = str[i] == END_OF_TEXT;

        if (!strIsEmpty)
            return;
        
        printf("! Строка не должна быть пустой.\n");
    } 
}

int readInt(const char *message, int minValue, int maxValue) {
    
    char str[STRING_LENGTH];
    char *end;
    
    while (true)
    {
        readLine(message, str);

        long long value = strtoll(str, &end, 10);

        bool valueIsNum = *end == END_OF_TEXT;
        if (!valueIsNum) {
            printf("! Введите целое число.\n");
            continue;
        }

        bool valueIsOutOfRange = (value < minValue || maxValue < value);

        if (valueIsOutOfRange) {
            printf("! Введите число в диапозоне от %d до %d.\n", minValue, maxValue);
            continue;
        }

        return (int)value;
    }
}

double readSalary() {

    char str[STRING_LENGTH];
    char *end;

    while (true) {
        readLine("Зарплата в рублях: ", str);

        int length = getStrLen(str);
        for (int i = 0; i < length; i++) {
            if (str[i] == ',')
                str[i] = '.';
        }

        double value = strtod(str, &end);

        bool valueIsNum = *end == END_OF_TEXT;
        if (!valueIsNum) {
            printf("! Введите число.\n");
            continue;
        }

        bool valueIsOutOfRange = !(MIN_SALARY <= value && value <= MAX_SALARY);
        if (valueIsOutOfRange) {
            printf("! Введите зарплату в диапозоне от %.0f до %.0f.\n", MIN_SALARY, MAX_SALARY);
            continue;
        }

        return value;
    }
}



bool isValidIndex(int index) {

    return 0 <= index && index < element_count;
}

bool isValidEmployeeIndex(int index) {

    return 0 <= index && index < element_count;
}

bool isValidArrayIndex(int index) {

    return 0 <= index && index < array_size;
}

void swapEmployees(int firstIndex, int secondIndex) {
    
    if (!isValidIndex(firstIndex) || !isValidIndex(secondIndex))
        return;
    
    if (firstIndex == secondIndex)
        return;

    int tempNumber = numbers[firstIndex];
    numbers[firstIndex] = numbers[secondIndex];
    numbers[secondIndex] = tempNumber;

    double tempSalary = salaries[firstIndex];
    salaries[firstIndex] = salaries[secondIndex];
    salaries[secondIndex] = tempSalary;

    int tempYear = years[firstIndex];
    years[firstIndex] = years[secondIndex];
    years[secondIndex] = tempYear;

    char tempJob[STRING_LENGTH];
    tryCopyStr(tempJob, jobs[firstIndex]);
    tryCopyStr(jobs[firstIndex], jobs[secondIndex]);
    tryCopyStr(jobs[secondIndex], tempJob);
}



bool tryResizeArray(int newSize) {
    
    if (newSize < element_count || newSize <= 0)
        return false;

    if (newSize == array_size)
        return true;
        
    int *tempNumbers = (int *)malloc(newSize * sizeof(int));
    char (*tempJobs)[STRING_LENGTH] = (char (*)[STRING_LENGTH])malloc(newSize * sizeof(char[STRING_LENGTH]));
    double *tempSalaries = (double *)malloc(newSize * sizeof(double));
    int *tempYears = (int *)malloc(newSize * sizeof(int));

    bool allocationFailed =
        (tempNumbers == NULL || tempJobs == NULL ||
        tempSalaries == NULL || tempYears == NULL);
    
    if (allocationFailed) {
        releaseMemory(tempNumbers, tempJobs, tempSalaries, tempYears);
        return false;
    }

    for (int i = 0; i < element_count; i++) {
        tempNumbers[i] = numbers[i];
        tempSalaries[i] = salaries[i];
        tempYears[i] = years[i];
        
        bool copyFailed = !tryCopyStr(tempJobs[i], jobs[i]);
        if (copyFailed) {
            releaseMemory(tempNumbers, tempJobs, tempSalaries, tempYears);
            return false;
        }
    }

    releaseMemory(numbers, jobs, salaries, years);

    numbers = tempNumbers;
    jobs = tempJobs;
    salaries = tempSalaries;
    years = tempYears;

    array_size = newSize;

    return true;
}

int findNumber(int number) {
    
    for (int id = 0; id < element_count; id++) {
        if (numbers[id] == number)
            return id;
    }

    return NOT_FOUND;
}

void inputEmployee(int index) {

    if (!isValidArrayIndex(index) || element_count < index)
        return;

    while (true) {
        int number = readInt("Табельный номер: ", MIN_NUMBER, MAX_NUMBER);
    
        int foundIndex = findNumber(number);
    
        bool numberExists = foundIndex != NOT_FOUND;
        bool numberBelongsToCurrentEmployee = foundIndex == index; 
        bool numberIsOccupied = numberExists && !numberBelongsToCurrentEmployee;
    
        if (numberIsOccupied) {
            printf("! Табельный номер занят.\n");
            continue;
        }

        numbers[index] = number;
        break;
    }

    readLine("Название должности: ", jobs[index]);

    salaries[index] = readSalary();

    years[index] = readInt("Стаж в полных годах: ", MIN_YEAR, MAX_YEAR);
}

void showEmployee(int index) {
    
    if (!isValidIndex(index))
        return;

    printf("%d | Таб. №%d | %s | %.2f | Стаж (лет): %d\n", 
        index + 1, numbers[index], jobs[index], salaries[index], years[index]);
}

void deleteEmployee(int index) {

    if (!isValidIndex(index))
        return;

    for (int i = index; i < element_count - 1; i++) {

        numbers[i] = numbers[i + 1];
        salaries[i] = salaries[i + 1];
        years[i] = years[i + 1];

        tryCopyStr(jobs[i], jobs[i + 1]);
    }

    element_count--;
}

void sortEmployees() {
    
    int mode = readInt("1 - табельный номер, 2 - зарплата, 3 - стаж: ",
        SORT_BY_NUMBER, SORT_BY_YEAR);

    bool sortByNumber = (mode == SORT_BY_NUMBER);
    bool sortBySalary = (mode == SORT_BY_SALARY);
    bool sortByYear = (mode == SORT_BY_YEAR);

    for (int i = 0; i < element_count - 1; i++) {

        bool wasSorted = true;

        for (int j = 0; j < element_count - i - 1; j++) {

            bool shouldSwap =
                (sortByNumber && numbers[j] > numbers[j + 1]) ||
                (sortBySalary && salaries[j] > salaries[j + 1]) ||
                (sortByYear && years[j] > years[j + 1]);


            if (shouldSwap) {
                swapEmployees(j, j + 1);
                wasSorted = false;
            }
        } 
        if (wasSorted) {
            break;
        }
    }

    printf("Список отсортирован.\n");
}

bool sameJob(const char firstJob[], const char secondJob[]) {

    int firstLength = getStrLen(firstJob);
    int secondLength = getStrLen(secondJob);

    if (firstLength != secondLength)
        return false;
    
    for (int i = 0; i < secondLength; i++) {
        if (firstJob[i] != secondJob[i])
            return false;
    }

    return true;
}

bool containsJob(const char firstJob[], const char part[]) {
    
    int jobLength = getStrLen(firstJob);
    int partLength = getStrLen(part);

    if (jobLength < partLength)
        return false;
    
    for (int i = 0; i <= jobLength - partLength; i++) {

        bool isMatch = true;

        for (int j = 0; j < partLength; j++) {
            if (firstJob[i + j] != part[j]) {
                isMatch = false;
                break;
            }
        }
        
        if (isMatch)
            return true;
    }
    
    return false;
}

void searchEmployees() {
    
    int mode = readInt("1 - по табельному номеру, 2 - по должности: ",
        SEARCH_BY_NUMBER, SEARCH_BY_JOB);

    if (mode == SEARCH_BY_NUMBER) {

        int number = readInt("Табельный номер: ", MIN_NUMBER, MAX_NUMBER);

        int index = findNumber(number);
        bool employeeExists = (index != NOT_FOUND);
        if (employeeExists)
            showEmployee(index);
        else
            printf("Сотрудника с табельным номером %d нет в системе.\n", number);

    } else {

        int foundCount = 0;
        char job[STRING_LENGTH];
        readLine("Название должности: ", job);
        
        for (int i = 0; i < element_count; i++) {
            if (containsJob(jobs[i], job)) {
                showEmployee(i);
                foundCount++;
            }
        }

        if (foundCount == 0)
            printf("Сотрудника с должностью %s нет в системе.\n", job);
        else
            printf("Найденом сотрудников: %d", foundCount);
    }
}

void statistics() {

    if (element_count == 0) {
        printf("! Массив пуст.\n");
        return;
    }

    double salariesSum = 0;

    for (int i = 0; i < element_count; i++) {
        salariesSum += salaries[i];
    }

    double averageSalary = salariesSum / element_count;

    printf("Всего сотрудников: %d\n", element_count);
    printf("Сумма зарплат: %.2f руб.\n", salariesSum);
    printf("Средняя зарплата: %.2f руб.\n", averageSalary);

    printf("\nСтатистика по должностям:\n");

    for (int i = 0; i < element_count; i++) {
        
        bool jobWasCounted = false;

        for (int j = 0; j < i; j++) {

            if (sameJob(jobs[i], jobs[j])) {
                jobWasCounted = true;
                break;
            }
        }
        
        if (jobWasCounted)
            continue;

        int jobCount = 0;
        double jobSalariesSum = 0;

        for (int j = i; j < element_count; j++) {

            if (sameJob(jobs[i], jobs[j])) {
                jobCount++;
                jobSalariesSum += salaries[j];
            }
        }

        double jobAverageSalary = jobSalariesSum / jobCount;

        printf("%s | Сотрудников: %d | Сумма зарплат: %.2f руб. | Средняя зарплата: %.2f руб.\n",
            jobs[i], jobCount, jobSalariesSum, jobAverageSalary);
    }
}

int main() {

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    const int MAX_ARRAY_SIZE = 1000000;

    while (true) {

        printf("\n========== УЧЁТ СОТРУДНИКОВ ==========\n");
        printf("Количество сотрудников: %d\n", element_count);
        printf("Размер массива: %d\n\n", array_size);

        printf("1. Создать массив\n");
        printf("2. Добавить сотрудника\n");
        printf("3. Удалить сотрудника по порядковому номеру\n");
        printf("4. Удалить сотрудника по табельному номеру\n");
        printf("5. Редактировать сотрудника\n");
        printf("6. Вывести всех сотрудников\n");
        printf("7. Сортировать сотрудников\n");
        printf("8. Найти сотрудников\n");
        printf("9. Вывести статистику\n");
        printf("10. Очистить массив\n");
        printf("11. Изменить размер массива\n");
        printf("12. Удалить массив\n");
        printf("0. Выйти из программы\n");

        int mode = readInt("\nВыберите действие: ", 0, 12);

        if (mode == 0) {
            freeArrays();
            return 0;
        }

        bool arrayExists = array_size > 0;
        bool arrayIsEmpty = element_count == 0;
        bool actionRequiresArray = mode != 1;
        bool actionRequiresEmployees = 3 <= mode && mode <= 9;

        if (actionRequiresArray && !arrayExists) {
            printf("! Сначала создайте массив.\n");
            continue;
        }

        if (actionRequiresEmployees && arrayIsEmpty) {
            printf("! Массив пуст.\n");
            continue;
        }

        switch (mode) {

            case 1: {

                if (arrayExists) {
                    printf("! Массив уже создан.\n");
                    break;
                }

                int size = readInt(
                    "Размер массива: ", 1, MAX_ARRAY_SIZE);

                if (tryResizeArray(size))
                    printf("Массив успешно создан.\n");
                else
                    printf("! Не удалось выделить память.\n");

                break;
            }

            case 2: {

                bool arrayIsFull = element_count == array_size;

                if (arrayIsFull) {

                    if (array_size == MAX_ARRAY_SIZE) {
                        printf("! Достигнут максимальный размер массива.\n");
                        break;
                    }

                    int newSize = array_size * 2;

                    if (MAX_ARRAY_SIZE < newSize)
                        newSize = MAX_ARRAY_SIZE;

                    if (!tryResizeArray(newSize)) {
                        printf("! Не удалось расширить массив.\n");
                        break;
                    }
                }

                inputEmployee(element_count);
                element_count++;

                printf("Сотрудник успешно добавлен.\n");

                break;
            }

            case 3: {

                int position = readInt(
                    "Порядковый номер сотрудника: ", 
                    1, element_count);

                deleteEmployee(position - 1);

                printf("Сотрудник успешно удалён.\n");

                break;
            }

            case 4: {

                int number = readInt(
                    "Табельный номер: ", MIN_NUMBER, MAX_NUMBER);

                int index = findNumber(number);

                if (index == NOT_FOUND) {
                    printf("! Сотрудник не найден.\n");
                    break;
                }

                deleteEmployee(index);

                printf("Сотрудник успешно удалён.\n");

                break;
            }

            case 5: {

                int position = readInt(
                    "Порядковый номер сотрудника: ",
                    1, element_count);

                int index = position - 1;

                printf("Текущие данные сотрудника:\n");
                showEmployee(index);

                printf("\nВведите новые данные:\n");
                inputEmployee(index);

                printf("Данные успешно изменены.\n");

                break;
            }

            case 6: {

                printf("\nСписок сотрудников:\n");

                for (int i = 0; i < element_count; i++) {
                    showEmployee(i);
                }

                break;
            }

            case 7: {

                sortEmployees();

                break;
            }

            case 8: {

                searchEmployees();

                break;
            }

            case 9: {

                statistics();

                break;
            }

            case 10: {

                element_count = 0;

                printf("Массив успешно очищен.\n");

                break;
            }

            case 11: {

                int minSize = element_count;

                if (minSize == 0)
                    minSize = 1;

                int newSize = readInt(
                    "Новый размер массива: ",
                    minSize, MAX_ARRAY_SIZE);

                if (tryResizeArray(newSize))
                    printf("Размер массива успешно изменён.\n");
                else
                    printf("! Не удалось изменить размер массива.\n");

                break;
            }

            case 12: {

                freeArrays();

                printf("Массив успешно удалён.\n");

                break;
            }
        }
    }
}