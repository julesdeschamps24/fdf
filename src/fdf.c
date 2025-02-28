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

int	main(int ac, char **av)
{
	t_coordinates	*coor;
	t_point			*points;
	t_prime_data	*p_data;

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
	p_data = prime_conversion(points);
	display_map(p_data, coor);
	free(p_data->prime);
	free(p_data);
	free_coor(coor);
	free(points);
}
//
// int i;
// color = 0xFFFF00;
//
// i = 0;
// while(i < p_data->size)
// {
// my_pixel_put(&img, (p_data->prime + i)->x, (p_data->prime + i)->y, color);
// if(i % 20 == 0)
// mlx_put_image_to_window(mlx, win, img.img, 0, 0);
// i++;
// }
