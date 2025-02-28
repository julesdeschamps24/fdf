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
#include <sys/types.h>
#include <unistd.h>

void draw_line(t_line_segment seg, t_mlx *lbx)
{
	int dx;
	int dy;
	int sx;
	int sy;

	dx = abs(seg.x1 - seg.x0);
	dy = abs(seg.y1 - seg.y0);
	if (seg.x0 < seg.x1)
		sx = -1;
	else 
		sx = 1;
	if (seg.y0 < seg.y1)
		sy = -1;
	else 
		sy = 1;
	
	// printf("start x: %d\n", (int)seg.x0);
	// printf("end x: %f\n", sx);
	// printf("start y: %d\n", (int)seg.y0);
	// printf("end y:%f\n", sy);
	// printf("err: %f\n", err);
}

void	print_coord(t_mlx *lbx, t_prime_data *p_data, t_coordinates *coor)
{
	int i;
	int color;

	i = 0;
	color = 0xFFFFFF;
	t_line_segment seg;
	while (i < p_data->size - 1)
	{
		seg.x0 = (p_data->prime + i)->x;
		seg.x1 = (p_data->prime + (i + 1))->x;
		seg.y0 = (p_data->prime + i)->y;
		seg.y1 = (p_data->prime + (i + 1))->x;
		// my_pixel_put(&lbx->img, (p_data->prime + i)->x, (p_data->prime + i)->y, color);
		// printf("f: %f\n", ((p_data->prime + i)->x) - (int)(p_data->prime + i)->x);
		// printf("d: %d\n", (int)(p_data->prime + i)->x);
		// 
		draw_line(seg, lbx);
		// printf("x: %f\n", (p_data->prime + i)->x);
		// printf("y: %f\n", (p_data->prime + i)->y);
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
