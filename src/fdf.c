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


int main(int ac, char **av)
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
	// p_data = prime_conversion(points);
	free_coor(coor);
	free(points);
}



// int	main(int ac, char **av)
// {
	// void			*mlx;
	// void			*win;
	// t_data			img;
	// t_coordinates	*coor;
	// t_point			*points;
	// t_prime_data	*p_data;
	// unsigned int	color;
// 
	// arg_num(ac);
	// coor = map_parse(av[1]);
	// if (!coor)
		// return (1);
	// points = init_three_dim(coor);
	// if (!points)
	// {
		// write(2, MEM_ALLOC_MSG, sizeof(MEM_ALLOC_MSG));
		// free_coor(coor);
		// return (1);
	// }
	// p_data = prime_conversion(points);

// 
// 
// 
// 
// 
// 
// 
	// mlx = mlx_init();
	// win = mlx_new_window(mlx, WIDTH, HEIGHT, "fdf");
	// img.img = mlx_new_image(mlx, WIDTH, HEIGHT);
	// img.addr = mlx_get_data_addr(img.img, &img.bits_per_pixel, &img.line_length,
			// &img.endian);
	// mlx_hook(win, 17, 0, close_win, mlx);
	// int i;
	// color = 0xFFFF00;
// 
	// i = 0;
	// while(i < p_data->size)
	// {
		// my_pixel_put(&img, (p_data->prime + i)->x, (p_data->prime + i)->y, color);
		// i++;
	// }
	// mlx_put_image_to_window(mlx, win, img.img, 0, 0);
	// mlx_key_hook(win, key_close_win, mlx);
// 
	// mlx_loop(mlx);
	// free_coor(coor);
	// free(p_data->prime);
	// free(p_data->scaled);
	// free(p_data);
	// free(points);
	// 
	// mlx_destroy_image(mlx, img.img);
	// mlx_destroy_window(mlx, win);
	// mlx_destroy_display(mlx);
	// free(mlx);
// }
