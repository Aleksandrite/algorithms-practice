#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

const int MAX_NUMBER = 2147483647;
const double MAX_SALARY = 1000000000;
const double MIN_SALARY = 1;
const int STRING_LENGTH = 150;

const char END_OF_TEXT = '\0';
const char ENTER = '\n';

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

bool tryResizeArray(int newSize) {
    
    if (newSize < element_count || newSize <= 0)
        return false;
        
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
}

int main(void) {

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    double number = readSalary();

    printf("Введёное число: %.2f руб.", number);
}