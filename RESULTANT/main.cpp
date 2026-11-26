#include<stdio.h>
#include<math.h>

double getMagnitude(double* p)
{
	double fx = *(p + 0); // *(p+0) = [p]
	double fy = *(p + 1); // *(p+1) = [p+1]
	double fz = *(p + 2); // *(p+2) = [p+2]

	return sqrt(fx * fx + fy * fy + fz * fz);
}

int getMaxIndex(double* mag, int count)
{
	int order[4] = { 0,1,2,3 };

	for (int i = 0;i < count - 1;i++)
	{
		for (int j = i + 1;j < count;j++)
		{
			if (*(mag + order[i]) < *(mag + order[j]))
			{
				int temp = order[i];
				order[i] = order[j];
				order[j] = temp;
			}
		}
	}

	return order[0];
}

int main()
{
	const char* strCableName[4] = { "Cable-1","Cable-2","Cable-3","Cable-4" };
	double dArrCableForce[4][3] =
	{
		{ 120.0,50.0,-30.0 },
		{ -80.0,140.0,60.0 },
		{ 45.0,-95.0,110.0 },
		{ -60.0,-70.0,-150 }
	};

	double mag[4] = { 0,0,0,0 };
	double sum[3] = { 0,0,0 };

	printf("%-9s %7s %7s %7s | %7s   [N]\n", "Force", "Fx", "Fy", "Fz", "|F|");

	for (int i = 0; i < 4; i++)
	{
		double* row = dArrCableForce[i];
		
		*(mag + i) = getMagnitude(row);
		
		sum[0] += *(row + 0);
		sum[1] += *(row + 1);
		sum[2] += *(row + 2);

		printf("%-9s %7.1f %7.1f %7.1f | %7.1f\n", *(strCableName + i), *(row + 0), *(row + 1), *(row + 2), *(mag + i));
	}

	double totalMag = getMagnitude(sum);
	
	printf("%-9s %7.1f %7.1f %7.1f | %7.1f\n","Resultant",sum[0], sum[1], sum[2], totalMag);
	
	int maxIdx = getMaxIndex(mag, 4);

	printf("Largest force : %s (%.1f N)\n", *(strCableName + maxIdx), *(mag + maxIdx));

	return 0;
}