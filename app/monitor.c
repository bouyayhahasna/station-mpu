#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define WIN 32

int main(int argc, char **argv)
{
	const char *path = argc > 1 ? argv[1] : "/dev/mpu6050";
	double w[WIN];
	int n = 0, idx = 0, count = 0;

	for (;;) {
		int x, y, z;
		FILE *f = fopen(path, "r");

		if (!f) {
			perror(path);
			return 1;
		}
		if (fscanf(f, "%d %d %d", &x, &y, &z) == 3) {
			double m = sqrt((double)x * x + (double)y * y + (double)z * z);

			if (n == WIN) {
				double s = 0, q = 0, mean, sd;
				int i;

				for (i = 0; i < WIN; i++)
					s += w[i];
				mean = s / WIN;
				for (i = 0; i < WIN; i++)
					q += (w[i] - mean) * (w[i] - mean);
				sd = sqrt(q / WIN);
				if (fabs(m - mean) > 3.0 * fmax(sd, 100.0))
					printf("ALERTE: |a|=%.0f (moy=%.0f, sd=%.0f)\n",
					       m, mean, sd);
				else if (count % 10 == 0)
					printf("ok: |a|=%.0f\n", m);
			}
			w[idx] = m;
			idx = (idx + 1) % WIN;
			if (n < WIN)
				n++;
			count++;
		}
		fclose(f);
		usleep(100000);
	}
}
