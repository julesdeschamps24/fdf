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

void	print_coord(t_mlx *lbx, t_prime_data *p_data, t_coordinates *coor)
{
	int i;
	int color;

	i = 0;
	color = 0xFFFF00;
	while (i < p_data->size)
	{
		// my_pixel_put(&lbx->img, (p_data->prime + i)->x, (p_data->prime + i)->y, color);
		printf("f: %f\n", ((p_data->prime + i)->x) - (int)(p_data->prime + i)->x);
		printf("d: %d\n", (int)(p_data->prime + i)->x);
		my_pixel_put(&lbx->img, 100, 0, color);
		i++;
	}
}

void	display_map(t_prime_data *p_data, t_coordinates *coor)
{
	t_mlx *lbx;

	lbx = malloc(sizeof(t_mlx) * 1);
	lbx->mlx = mlx_init();
	lbx->win = mlx_new_window(lbx->mlx, WIDTH, HEIGHT, "fdf");
	lbx->img.img = mlx_new_image(lbx->mlx, WIDTH, HEIGHT);
	lbx->img.addr = mlx_get_data_addr(lbx->img.img, &lbx->img.bits_per_pixel, &lbx->img.line_length,
			&lbx->img.endian);
	mlx_hook(lbx->win, 17, 0, close_win, lbx->mlx);
	print_coord(lbx, p_data, coor);
	mlx_put_image_to_window(lbx->mlx, lbx->win, lbx->img.img, 0, 0);
	mlx_key_hook(lbx->win, key_close_win, lbx->mlx);
	mlx_loop(lbx->mlx);
	mlx_destroy_image(lbx->mlx, lbx->img.img);
	mlx_destroy_window(lbx->mlx, lbx->win);
	mlx_destroy_display(lbx->mlx);
	free(lbx->mlx);
	free(lbx);
}
