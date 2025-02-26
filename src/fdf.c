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

// toujours penser aux protections

void print_data(t_prime_data *p_data)
{
	int i;

	i = 0;
	p_data->scaled = malloc(sizeof(t_iso) * p_data->size);
	p_data->height = p_data->max_y - p_data->min_y;
	p_data->width = p_data->max_x - p_data->min_x;
	p_data->scale_x = WIDTH / p_data->width;
	p_data->scale_y = LENGTH / p_data->height;
	if(p_data->scale_x < p_data->scale_y)
		p_data->f_scale = p_data->scale_x;
	else
		p_data->f_scale = p_data->scale_y;
	p_data->offset_x = (WIDTH - p_data->width * p_data->f_scale) / 2;
	p_data->offset_y = (LENGTH - p_data->height * p_data->f_scale) / 2;
	while (i < p_data->size)
	{
		(p_data->scaled + i)->x = ((p_data->prime + i)->x - p_data->min_x) * p_data->f_scale + p_data->offset_x;
		(p_data->scaled + i)->y = ((p_data->prime + i)->y - p_data->min_y) * p_data->f_scale + p_data->offset_y;
		i++;
	}
}

t_prime_data	*convert_iso(t_point *points)
{
	int				i;
	t_prime_data	*p_data;

	i = 0;
	p_data = malloc(sizeof(t_prime_data) * 1);
	p_data->prime = malloc(sizeof(t_iso) * points->size);
	while (i < points->size)
	{
		(p_data->prime + i)->x = ((points + i)->x - (points + i)->y) * cos(0);
		(p_data->prime + i)->y = ((points + i)->x + (points + i)->y) * sin(210)
			- (points + i)->z;
		if(i == 0)
		{
			p_data->max_x = (p_data->prime + i)->x;
			p_data->min_x = (p_data->prime + i)->x;
			p_data->max_y = (p_data->prime + i)->y;
			p_data->min_y = (p_data->prime + i)->y;
		}
		else
		{
			if((p_data->prime + i)->x > p_data->max_x)
				p_data->max_x = (p_data->prime + i)->x;
			if((p_data->prime + i)->x < p_data->min_x)
				p_data->min_x = (p_data->prime + i)->x;
			if((p_data->prime + i)->y > p_data->max_y)
				p_data->max_y = (p_data->prime + i)->y;
			if((p_data->prime + i)->y < p_data->min_y)
				p_data->min_y = (p_data->prime + i)->y;
		}
		i++;
	}
	p_data->size = points->size;
	print_data(p_data);
	return (p_data);
}

void print_map(t_prime_data *p_data, void *mlx, void *win, t_data img)
{
	unsigned int color;
	int i;

	color = 0xD89CF6;
	i = 0;
	int dx;
	int dy;

	dx = 0;
	while (i < p_data->size)
	{
		usleep(10000);
		// while(dx < 10)
		// {
			my_pixel_put(&img, (p_data->scaled + i)->x, (p_data->scaled + i)->y, color);
			// dx++;
		// }
		mlx_put_image_to_window(mlx, win, img.img, 0, 0);
		i++;
	}
}

int	main(int ac, char **av)
{
	void			*mlx;
	void			*win;
	t_data			img;
	t_coordinates	*coor;
	t_point			*points;
	t_prime_data	*p_data;
	unsigned int	color;
	int				i;

	arg_num(ac);
	coor = map_parse(av[1]);
	if (!coor)
		return (1);
	points = init_three_dim(coor);
	if (!points)
	{
		write(2, MEM_ALLOC_MSG, sizeof(MEM_ALLOC_MSG));
		free_coor(coor);
		return (1);
	}
	p_data = convert_iso(points);
	i = 0;
	mlx = mlx_init();
	win = mlx_new_window(mlx, 500, 500, "fdf");
	img.img = mlx_new_image(mlx, 500, 500);
	img.addr = mlx_get_data_addr(img.img, &img.bits_per_pixel, &img.line_length,
			&img.endian);
	mlx_hook(win, 17, 0, close_win, mlx);
	mlx_key_hook(win, key_close_win, mlx);
	print_map(p_data, mlx, win, img);

	mlx_loop(mlx);
	free_coor(coor);
	free(p_data->prime);
	free(p_data);
	free(points);
	//
	mlx_destroy_image(mlx, img.img);
	mlx_destroy_window(mlx, win);
	mlx_destroy_display(mlx);
	free(mlx);
}
