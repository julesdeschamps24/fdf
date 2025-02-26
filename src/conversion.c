#include "error.h"
#include "fdf.h"
#include "libft.h"
#include <fcntl.h>
#include <math.h>
#include <mlx.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// static void	add_points(t_point *points, t_coordinates *coor, size_t *i, size_t y)
// {
	// size_t	j;
	// int		height_ref;
// 
	// j = 0;
	// if (coor->lowest < 0)
	// {
		// if ((coor->lowest * -1) > coor->highest)
			// height_ref = (coor->lowest * -1);
	// }
	// else
		// height_ref = coor->highest;
	// while (j < coor->max_x)
	// {
		// (points + *i)->x = ((float)j / (coor->max_x - 1));
		// (points + *i)->y = ((float)y / (coor->max_y - 1));
		// (points + *i)->z = ((float)coor->z[*i] / height_ref);
		// ++(*i);
		// ++j;
	// }
// }
// 
// t_point	*init_three_dim(t_coordinates *coor)
// {
	// size_t	i;
	// size_t	y;
	// t_point	*points;
// 
	// i = 0;
	// y = 0;
	// points = malloc(sizeof(t_point) * coor->max_z);
	// if (!points)
		// return (NULL);
	// while (i < coor->max_z)
	// {
		// add_points(points, coor, &i, y);
		// ++y;
	// }
	// points->size = coor->max_z;
	// return (points);
// }

static void	add_points(t_point *points, t_coordinates *coor, int *i, int y)
{
	size_t	j;

	j = 0;
	while (j < coor->max_x)
	{
		(points + *i)->x = j;
		(points + *i)->y = y;
		(points + *i)->z = coor->z[*i];
		++(*i);
		++j;
	}
}

t_point	*init_three_dim(t_coordinates *coor)
{
	int	i;
	int	y;
	t_point	*points;

	i = 0;
	y = 0;
	points = malloc(sizeof(t_point) * coor->max_z);
	if (!points)
		return (NULL);
	while (i < (int)coor->max_z)
	{
		add_points(points, coor, &i, y);
		++y;
	}
	points->size = coor->max_z;
	return (points);
}

