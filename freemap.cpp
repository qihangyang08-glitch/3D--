#include <stdlib.h>
void freemap(int**** wlocation)
{
	int i, j, k, n;
	for (i = 0; i < 10; i++)
	{
		for (j = 0; j < 5; j++)
		{
			for (k = 0; k < 4; k++)
				free(wlocation[i][j][k]);
			free(wlocation[i][j]);
		}
		free(wlocation[i]);
	}
	free(wlocation);
}
