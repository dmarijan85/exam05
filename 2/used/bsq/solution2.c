#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct s_map
{
	int lines, width;

	char full, obstacle, empty;
	char *map;

	int sqdimension, sqx, sqy;
} t_map;

void free_map(t_map *map)
{
	if (map)
	{
		if (map->map)
		{
			free(map->map);
			map->map = NULL;
		}
		free(map);
	}
}

int ft_strlen(char *str)
{
	int i = 0;
	while (str[i])
		i++;
	return i;
}


t_map *process_map(char *filename)
{
	FILE *file = NULL;
	if (filename)
		file = fopen(filename, "r");
	else
		file = stdin;

	if (!file)
		return NULL;

	t_map *map = malloc(sizeof(t_map));
	map->map = NULL;

	if (fscanf(file, "%d %c %c %c\n", &map->lines, &map->empty, &map->obstacle, &map->full) != 4)
	{
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}

	map->width = 0;
	char *line = NULL;
	size_t len = 0;

	if (getline(&line, &len, file) == -1)
	{
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}

	int linelen = ft_strlen(line);
	if (line[linelen - 1] == '\n')
		line[linelen - 1] = '\0';
	
	map->width = linelen - 1;
	map->map = malloc(map->lines * map->width * sizeof(char));

	for (int i = 0; i < map->width; i++)
		map->map[i] = line[i];

	free(line);

	for (int i = 1; i < map->lines; i++)
	{
		line = NULL;
		len = 0;

		if (getline(&line, &len, file) == -1)
		{
			free_map(map);
			if (filename)
				fclose(file);
			return NULL;
		}
		
		linelen = ft_strlen(line);
		if (line[linelen - 1] == '\n')
			line[linelen - 1] = '\0';

		if (ft_strlen(line) != map->width)
		{
			free(line);
			free_map(map);
			if (filename)
				fclose(file);
			return NULL;
		}

		for (int j = 0; j < map->width; j++)
			map->map[i * map->width + j] = line[j];
		free(line);
	}

	if (filename)
		fclose(file);
	return map;
}

bool valid_map(t_map *map)
{
	if (!map || map->width <= 0 || map->lines <= 0)
		return false;

	if (map->full == map->obstacle || map->full == map->empty || map->obstacle == map->empty)
		return false;

	for (int y = 0; y < map->lines; y++)
	{
		for (int x = 0; x < map->width; x++)
		{
			char c = map->map[y * map->width + x];
			if (c != map->empty && c != map->obstacle)
				return false;
		}
	}

	return true;
}

bool valid_square(t_map *map, int ox, int oy, int dimension)
{
	for (int y = 0; y < dimension; y++)
		for (int x = 0; x < dimension; x++)
			if (map->map[(oy + y) * map->width + (ox + x)] == map->obstacle)
				return false;
	return true;
}

void do_bsq(t_map *map)
{
	int sqheight = map->lines;
	int sqwidth = map->width;
	int dimension = sqwidth > sqheight ? sqheight : sqwidth;

	while (dimension > 0)
	{	
		for (int y = 0; y + dimension <= sqheight; y++)
		{
			for (int x = 0; x + dimension <= sqwidth; x++)
			{
				if (valid_square(map, x, y, dimension))
				{
					map->sqdimension = dimension;
					map->sqx = x;
					map->sqy = y;
					return ;
				}
			}
		}
		dimension--;
	}

	map->sqdimension = 0;
	map->sqx = 0;
	map->sqy = 0;
}

void print_result(t_map *map)
{
	for (int y = 0; y < map->lines; y++)
	{
		for (int x = 0; x < map->width; x++)
		{
			if (x >= map->sqx && x < map->sqx + map->sqdimension &&
				y >= map->sqy && y < map->sqy + map->sqdimension)
				fprintf(stdout, "%c", map->full);
			else
				fprintf(stdout, "%c", map->map[y * map->width + x]);
		}
		fprintf(stdout, "\n");
	}
}

void parse(char *filename)
{
	t_map *map = process_map(filename);

	if (!map || !valid_map(map))
	{
		fprintf(stderr, "map error\n");
		if (map)
			free_map(map);
		return ;
	}

	do_bsq(map);
	print_result(map);
	free_map(map);
}


int main(int argc, char **argv)
{
	if (argc == 1)
		parse(NULL);
	else
		for (int i = 1; i < argc; i++)
			parse(argv[i]);
	
	return 0;
}
