#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

/* 함수 원형 선언 */
void GenRandSeed(void);
unsigned int GenRandNum(unsigned int nRange);
void GenerateArray(double* arr, int size, int isReal);
void CalcSortArray(double* arr, int size, int order);
void PrintArray(const double* arr, int size, int isReal, const char* label);

/* 현재 시간 기반 난수 시드 초기화 */
void GenRandSeed(void)
{
    srand((unsigned int)(time(NULL)));
    return;
}

/* 0 ~ (nRange - 1) 범위의 정수 난수 반환 */
unsigned int GenRandNum(unsigned int nRange)
{
    unsigned int nRes = 0;
    unsigned int nNum = rand();
    nRes = ((unsigned int)(nNum) % (nRange));
    return nRes;
}

int main(void)
{
    double arr[SIZE];      /* 난수 저장 배열 */
    double* ptr = arr;     /* 배열 시작 주소 포인터 */
    int typeChoice = 0;    /* 1: 정수, 2: 실수 */
    int orderChoice = 0;   /* 1: 오름차순, 2: 내림차순 */

    GenRandSeed();

    /* 1. 데이터 타입 선택 (1: Integer, 2: Real) */
    printf("Select data type (1: Integer, 2: Real): ");
    if (scanf_s("%d", &typeChoice) != 1 || (typeChoice != 1 && typeChoice != 2))
    {
        printf("Invalid input. Proceeding with default (Real).\n");
        typeChoice = 2;
    }
    int isReal = (typeChoice == 2) ? 1 : 0;

    /* -100.0 ~ +100.0 범위의 난수 배열 생성 및 출력 */
    GenerateArray(ptr, SIZE, isReal);
    PrintArray(ptr, SIZE, isReal, "Generated Random Array");

    /* 2. 정렬 방향 선택 (1: Ascending, 2: Descending) */
    printf("\nSelect sorting order (1: Ascending, 2: Descending): ");
    if (scanf_s("%d", &orderChoice) != 1 || (orderChoice != 1 && orderChoice != 2))
    {
        printf("Invalid input. Proceeding with default (Ascending).\n");
        orderChoice = 1;
    }

    /* 정렬 수행 및 결과 출력 */
    CalcSortArray(ptr, SIZE, orderChoice);
    if (orderChoice == 1)
    {
        PrintArray(ptr, SIZE, isReal, "Sorted Array (Ascending)");
    }
    else
    {
        PrintArray(ptr, SIZE, isReal, "Sorted Array (Descending)");
    }

    system("pause");
    return 0;
}

/* -100.0 ~ +100.0 범위의 난수로 배열 채우기 (isReal: 1이면 실수, 0이면 정수) */
void GenerateArray(double* arr, int size, int isReal)
{
    for (int i = 0; i < size; i++)
    {
        double val = 0.0;

        if (isReal)
        {
            /* 0 ~ 20000 생성 후 -100.00 ~ +100.00 실수 변환 */
            val = ((double)GenRandNum(20001) / 100.0) - 100.0;
        }
        else
        {
            /* 0 ~ 200 생성 후 -100 ~ +100 정수 변환 */
            val = (double)((int)GenRandNum(201) - 100);
        }

        *(arr + i) = val;
    }
}

/* 선택한 방향(1: 오름차순, 2: 내림차순)으로 버블 정렬 수행 */
void CalcSortArray(double* arr, int size, int order)
{
    int i, j;
    double temp;

    for (i = 0; i < size - 1; i++)
    {
        for (j = 0; j < size - 1 - i; j++)
        {
            int shouldSwap = 0;

            if (order == 1 && *(arr + j) > arr[j + 1])
            {
                shouldSwap = 1;
            }
            else if (order == 2 && *(arr + j) < arr[j + 1])
            {
                shouldSwap = 1;
            }

            if (shouldSwap)
            {
                temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                arr[j + 1] = temp;
            }
        }
    }
}

/* 상태 라벨과 함께 배열 요소 출력 (정수/실수 형식 구분) */
void PrintArray(const double* arr, int size, int isReal, const char* label)
{
    printf("\n[%s]\n", label);
    for (int i = 0; i < size; i++)
    {
        if (isReal)
        {
            printf("%.2f ", *(arr + i));
        }
        else
        {
            printf("%.0f ", *(arr + i));
        }
    }
    printf("\n");
}
