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


// static void	add_points(t_point *points, t_coordinates *coor, int *i, int y)
// {
	// size_t	j;
// // size_t	j;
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

	// j = 0;
	// while (j < coor->max_x)
	// {
		// (points + *i)->x = j;
		// (points + *i)->y = y;
		// (points + *i)->z = coor->z[*i];
		// ++(*i);
		// ++j;
	// }
// }
// 
// t_point	*init_three_dim(t_coordinates *coor)
// {
	// int	i;
	// int	y;
	// t_point	*points;
// 
	// i = 0;
	// y = 0;
	// points = malloc(sizeof(t_point) * coor->max_z);
	// if (!points)
		// return (NULL);
	// while (i < (int)coor->max_z)
	// {
		// add_points(points, coor, &i, y);
		// ++y;
	// }
	// points->size = coor->max_z;
	// return (points);
// }

static void	add_points(t_point *points, t_coordinates *coor, size_t *i, size_t y)
{
	size_t	j;
	int		height_ref;

	j = 0;
	height_ref = 0;
	if (coor->lowest < 0)
	{
		if ((coor->lowest * -1) > coor->highest)
			height_ref = (coor->lowest * -1);
		else
			height_ref = (coor->highest);
	}
	else
		height_ref = coor->highest;
	while (j < coor->max_x)
	{
		(points + *i)->x = ((float)j / (coor->max_x - 1));
		(points + *i)->y = ((float)y / (coor->max_y - 1));
		if(height_ref != 0)
			(points + *i)->z = ((float)coor->z[*i] / height_ref);
		else
			(points + *i)->z = 0;
		++(*i);
		++j;
	}
}

t_point	*init_three_dim(t_coordinates *coor)
{
	size_t	i;
	size_t	y;
	t_point	*points;

	i = 0;
	y = 0;
	points = malloc(sizeof(t_point) * coor->max_z);
	if (!points)
		return (NULL);
	while (i < coor->max_z)
	{
		add_points(points, coor, &i, y);
		++y;
	}
	points->size = coor->max_z;
	return (points);
}


static void get_p_data(t_prime_data *p_data)
{
	int i;

	i = 0;
	while(i < p_data->size)
	{
		// if(i == 0)
		// {
			// p_data->max_x = (p_data->prime + i)->x;
			// p_data->min_x = (p_data->prime + i)->x;
			// p_data->max_y = (p_data->prime + i)->y;
			// p_data->min_y = (p_data->prime + i)->y;
		// }
		// else
		// {
			// if((p_data->prime + i)->x > p_data->max_x)
				// p_data->max_x = (p_data->prime + i)->x;
			// if((p_data->prime + i)->x < p_data->min_x)
				// p_data->min_x = (p_data->prime + i)->x;
			// if((p_data->prime + i)->y > p_data->max_y)
				// p_data->max_y = (p_data->prime + i)->y;
			// if((p_data->prime + i)->y < p_data->min_y)
				// p_data->min_y = (p_data->prime + i)->y;
		// }

		// printf("x: %f\n", (p_data->prime + i)->x);
		// printf("y: %f\n", (p_data->prime + i)->y);
		i++;
	}
}

static void prime_calc(t_prime_data *p_data, t_point *points)
{
	int i;
	int z_scale;

	i = 0;
	z_scale = 100;
	p_data->offset_x = WIDTH / 2;
	p_data->offset_y = HEIGHT / 3;
	p_data->size = points->size;
	if(WIDTH < HEIGHT)
		p_data->f_scale = WIDTH / 2;
	else
		p_data->f_scale = HEIGHT / 2;
	while(i < p_data->size)
	{
		
		(points+ i)->x *= p_data->f_scale;
		(points+ i)->y *= p_data->f_scale;
		(p_data->prime + i)->x = ((points + i)->x - (points + i)->y) * cos(30 * M_PI / 180);
		(p_data->prime + i)->y = ((points + i)->x + (points + i)->y) * sin(30 * M_PI / 180) - (points + i)->z * z_scale;
		(p_data->prime + i)->x += p_data->offset_x;
		(p_data->prime + i)->y += p_data->offset_y;
		i++;
	}
	get_p_data(p_data);
}


t_prime_data *prime_conversion(t_point *points)
{
	t_prime_data *p_data;

	p_data = malloc(sizeof(t_prime_data) * 1);
	if(!p_data)
		return (NULL);
	p_data->prime = malloc(sizeof(t_iso) * points->size);
	if(!p_data->prime)
	{
		free(p_data);
		return (NULL);
	}
	prime_calc(p_data, points);
	return (p_data);
}
