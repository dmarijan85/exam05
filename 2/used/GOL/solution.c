#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

int main(int argc, char **argv)
{
	if (argc != 4)
		return 1;
	
	int width = atoi(argv[1]);
	int height = atoi(argv[2]);
	int iters = atoi(argv[3]);

	char grid[height][width];
	for (int y = 0; y < height; y++)
		for (int x = 0; x < width; x++)
			grid[y][x] = ' ';
	
	char c;
	int xp, yp = 0;
	bool drawing = false;
	while(read(0, &c, 1) > 0)
	{
		if (c == 'w')
			yp--;
		else if (c == 'a')
			xp--;
		else if (c == 's')
			yp++;
		else if (c == 'd')
			xp++;
		else if (c == 'x')
			drawing = !drawing;
		else if (c == '\n')
			break ;
		else
			return 1;

		if (yp < 0 || xp < 0 || yp > height || xp > width)
			return 1;
		if (drawing)
			grid[yp][xp] = '0';
	}


	char neogrid[height][width];
	for (int i = 0; i < iters; i++)
	{
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				int n_alive = 0;
				for (int dy = -1; dy < 2; dy++)
				{
					for (int dx = -1; dx < 2; dx++)
					{
						int ny = y + dy;
						int nx = y + dx;

						if (!(ny == y && nx == x)
								&& ny >= 0 && ny < height
								&& nx >= 0 && nx < width
								&& grid[ny][nx] == '0')
							n_alive++;
					}
				}


				if (n_alive == 3 || (grid[y][x] == '0' && n_alive == 2))
					neogrid[y][x] = '0';
				else
					neogrid[y][x] = ' ';
			}
		}

		for (int y = 0; y < height; y++)
			for (int x = 0; x < width; x++)
				grid[y][x] = neogrid[y][x];
	}

	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
			write(1, &grid[y][x], 1);
		write(1, "\n", 1);
	}

	return 0;	
}
