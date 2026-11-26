#include<stdio.h>

void sort(double arr[5])
{
	double temp;
	for (int i = 0; i < 4; i++)
	{
		for (int j = i + 1; j < 5; j++)
		{
			if (arr[i] > arr[j])
			{
				temp = arr[i];
				arr[i] = arr[j];
				arr[j] = temp;
			}
		}
	}
}

int main()
{
	double dArrEngATemp[5] = { 612.5, 618.0, 615.3, 620.1, 616.4 };
	double dArrEngBTemp[5] = { 605.2, 640.8, 598.7, 652.3, 610.0 };
	double dArrEngCTemp[5] = { 630.0, 628.4, 633.9, 631.2, 629.5 };

	const char* strEngName[3] = { "ENG-A", "ENG-B", "ENG-C" };

	double* dEgt[3] = { dArrEngATemp, dArrEngBTemp, dArrEngCTemp };

	double maxRange = 0;

	int maxIndex = 0;

	printf("Engine\t   #1\t  #2\t #3\t#4     #5 |    Min    Max  Range\n");

	for (int i = 0; i < 3; i++)
	{
		printf("%s  ", strEngName[i]);

		for (int j = 0; j < 5; j++)
		{
			printf("%6.1f ", dEgt[i][j]);
		}

		sort(dEgt[i]);

		double min = dEgt[i][0];
		double max = dEgt[i][4];
		double range = max - min;

		printf("|  %.1f  %.1f%7.1f\n", min, max, range);

		if (range > maxRange)
		{
			maxRange = range;
			maxIndex = i;
		}
	}

	printf("Largest variation : %s (%.1f deg C)\n", strEngName[maxIndex], maxRange);

	return 0;
}