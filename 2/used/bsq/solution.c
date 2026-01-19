#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct s_map
{
	int lines;
	int width;

	char full;
	char obstacle;
	char empty;
	char *map; //mapmap is a concatenation of each line of the map, not separated.
	
	//result
	int sqdimension;
	int sqxstart;
	int sqystart;
} t_map;

typedef struct s_sq
{
	int y;
	int x;
	int area;
} t_sq;

void free_map(t_map *map)
{
	if (map)
	{
		if (map->map)
			free(map->map);
		map->map = NULL;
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

//parses the map into our map struct
t_map *read_map(char *filename)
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
	int i = 0;
	size_t len = 0;

	//read first line for width
	if (getline(&line, &len, file) == -1)
	{
		free(map);
		if (filename)
			fclose(file);
		return NULL;
	}

	int line_len = ft_strlen(line);
	if (line[line_len - 1] == '\n')
		line[line_len - 1] = '\0';
	
	map->width = line_len - 1;
	map->map = malloc(map->lines * map->width * sizeof(char));

	
	//finally, copy the first line
	for (int j = 0; j < map->width; j++)
		map->map[j] = line[j];

	free(line);
	i = 1;

	//loop for each line. init width on first go and on the rest make sure it doesnt vary
	while (i < map->lines)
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

		line_len = ft_strlen(line);
		if (line[line_len - 1] == '\n')
			line[line_len - 1] = '\0';

		if (ft_strlen(line) != map->width)
		{
			free(line);
			free_map(map);
			if (filename)
				fclose(file);
			return NULL;
		}
		
		//copy the line into mapmap
		for (int j = 0; j < map->width; j++)
			map->map[i * map->width + j] = line[j];
		free(line);
		i++;
	}

	if (filename)
		fclose(file);

	return map;
}

//check for illegal shit
bool valid_map(t_map *map)
{
	if (!map || map->lines <= 0 || map->width <= 0)
		return false;
	
	if (map->empty == map->obstacle || map->empty == map->full || map->obstacle == map->full)
		return false;

	//simple loop through mapmap making sure there arent any stray, illegal chars
	for (int i = 0; i < map->lines; i++)
	{
		int j = 0;
		while (j < map->width)
		{
			char c = map->map[i * map->width + j];
			if (c != map->empty && c != map->obstacle)
				return false;
			j++;
		}
	}

	return true;
}

bool check_sq(t_map *map, int xstart, int ystart, int dimension)
{
	for (int y = 0; y < dimension; y++)
		for (int x = 0; x < dimension; x++)
			if (map->map[(ystart + y) * map->width + (xstart + x)] == map->obstacle)
				return false;
	return true;
}

void find_bsq(t_map *map)
{
	int sqlensize = map->width;
	int sqheightsize = map->lines;
	int dimension = sqlensize > sqheightsize ? sqheightsize : sqlensize;

	while (dimension > 0)
	{
		
		for (int y = 0; y + dimension <= sqheightsize; y++)
		{
			for (int x = 0; x + dimension <= sqlensize; x++)
			{
				if (check_sq(map, x, y, dimension) == true)
				{
					map->sqdimension = dimension;
					map->sqxstart = x;
					map->sqystart = y;
					return ;
				}
			}
		}
		dimension--;
	}
	
	map->sqdimension = 0;
	map->sqxstart = 0;
	map->sqystart = 0;
}

void print_result(t_map *map)
{
	for (int y = 0; y < map->lines; y++)
	{
		for (int x = 0; x < map->width; x++)
		{
			if (x >= map->sqxstart && x < map->sqxstart + map->sqdimension &&
				y >= map->sqystart && y < map->sqystart + map->sqdimension)
				fprintf(stdout, "%c", map->full);
			else
				fprintf(stdout, "%c", map->map[y * map->width + x]);
		}
		fprintf(stdout, "\n");
	}
}

//filename comes from argv, so no need to worry about freeing it
void parse_file(char *filename)
{
	t_map *map = read_map(filename);
	if (!map || !valid_map(map))
	{
		fprintf(stderr, "map error\n");
		if (map)
			free_map(map);
		return ;
	}


	/*for (int i = 0; i < map->lines; i++)
	{
		for (int j = 0; j < map->width; j++)
		{
			fprintf(stdout, "%c", map->map[i*map->width + j]);
		}
		fprintf(stdout, "\n");
	}
		fprintf(stdout, "\n");*/
	find_bsq(map);
	print_result(map);
	free_map(map);
}

int main(int argc, char **argv)
{
	if (argc != 1)
		for (int i = 1; i < argc; i++)
			parse_file(argv[i]);
	else
		parse_file(NULL);

	return 0;
}
