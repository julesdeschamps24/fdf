#include "error.h"
#include "fdf.h"
#include "libft.h"
#include <fcntl.h>
#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int	count_x(t_coordinates *coor, int *i)
{
	int	x;

	x = 0;
	while (coor->map [*i] && coor->map[*i] != '\n')
	{
		while (coor->map[*i] && coor->map[*i] == ' ')
			(*i)++;
		while (coor->map[*i] != '\n' && coor->map[*i] != ' ')
			(*i)++;
		if (coor->map[*i - 1] == ' ' && coor->map[*i] == '\n')
			break ;
		x++;
	}
	return (x);
}

void	init_coor(t_coordinates *coor)
{
	int	i;
	int	x;

	i = 0;
	x = 0;
	while (coor->map[i])
	{
		if (coor->max_y == 0 && coor->map[i] != '\n')
			coor->max_x = count_x(coor, &i);
		x = count_x(coor, &i);
		if (coor->map[i] == '\n')
			coor->max_y++;
		if (coor->max_x != x && coor->max_y > 1)
		{
			write(2, INVALID_MAP_MSG, 12);
			coor->valid = false;
			return ;
		}
		i++;
	}
}
