#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

/* 함수 원형 선언 */
void GenRandSeed(void);
unsigned int GenRandNum(unsigned int nRange);
void GenerateArray(double* arr, int size, int isReal);
void CalcInverseArray(const double* src, double* dst, int size);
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
    double input_arr[SIZE];        /* 원본 난수 배열 */
    double inverse_arr[SIZE];      /* 역순 변환 배열 */
    double* ptr_in = input_arr;    /* 원본 배열 포인터 */
    double* ptr_inv = inverse_arr; /* 역순 배열 포인터 */
    int typeChoice = 0;            /* 1: 정수, 2: 실수 */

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
    GenerateArray(ptr_in, SIZE, isReal);
    PrintArray(ptr_in, SIZE, isReal, "Generated Random Array");

    /* 2. 포인터 기반 역순 배열 계산 및 출력 */
    CalcInverseArray(ptr_in, ptr_inv, SIZE);
    PrintArray(ptr_inv, SIZE, isReal, "Reversed Array");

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

/* src 배열을 뒤에서부터 읽어 dst 배열에 역순으로 저장 */
void CalcInverseArray(const double* src, double* dst, int size)
{
    for (int i = 0; i < size; i++)
    {
        *(dst + i) = *(src + (size - 1 - i));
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
