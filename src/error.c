#include "fdf.h"
#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void	arg_num(int ac)
{
	if (ac != 2)
	{
		write(2, "Incorrect number of arguments\n", 30);
		write(2, "Usage: ./fdf <file_path>\n", 25);
		exit(EXIT_FAILURE);
	}
}

void	map_error(int fd, int br, t_coordinates *coor)
{
	if (fd < 0)
		write(2, "Invalid map\n", 12);
	if (br < 0)
	{
		write(2, "Error while reading maps\n", 26);
		free(coor->map);
	}
	if (coor->map == NULL)
		write(2, "Memory allocation failed.\n", 26);
	free(coor);
	exit(EXIT_FAILURE);
}

void memory_fail(void)
{
		write(2, "Memory allocation failed.\n", 26);
		exit(EXIT_FAILURE);
}
// invalid size of map
// invalid arg ex
