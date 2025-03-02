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
	int sx;
	int sy;
	int i;

	i = 0;
	if (seg.x0 < seg.x1)
		sx = 1;
	else 
		sx = -1;
	if (seg.y0 < seg.y1)
		sy = 1;
	else 
		sy = -1;
	
	my_pixel_put(&lbx->img, seg.x0, seg.y0, 0xFFFFFF);
	mlx_put_image_to_window(lbx->mlx, lbx->win, lbx->img.img, 0, 0);
	// printf("%f\n", big);
	// printf("%f\n", shortest);
		// usleep(10000);
	// printf("start x: %d\n", (int)seg.x0);
	// printf("end x: %d\n", (int)seg.x1);
	// printf("sy: %d\n", dy);
	// printf("sx: %d\n", dx);
	// printf("err: %f\n", err);
	// printf("e2: %d\n", e2);
	// printf("start y: %d\n", (int)seg.y0);
	// printf("end y:%d\n", (int)seg.y1);
}

void	print_coord(t_mlx *lbx, t_prime_data *p_data, t_coordinates *coor)
{
	int i;
	int j;
	int k;
	int color;

	i = 0;
	k = 0;
	color = 0xFFFFFF;
	t_line_segment seg;
	while(k < (int)coor->max_y - 1)
	{
		j = 0;
		while(j < (int)coor->max_x - 1)
		{
			seg.x0 = (p_data->prime + i)->x;
			seg.x1 = (p_data->prime + (i + 1))->x;
			seg.y0 = (p_data->prime + i)->y;
			seg.y1 = (p_data->prime + (i + 1))->y;
			draw_line(seg, lbx);
			seg.x0 = (p_data->prime + i)->x;
			seg.x1 = (p_data->prime + coor->max_x)->x;
			seg.y0 = (p_data->prime + i)->y;
			seg.y1 = (p_data->prime + coor->max_x)->y;
			draw_line(seg, lbx);
			i++;
			j++;
		}
		k++;
	}
	// {
		// seg.x0 = (p_data->prime + i)->x;
		// seg.x1 = (p_data->prime + (i + 1))->x;
		// seg.y0 = (p_data->prime + i)->y;
		seg.x0 = 301;
		seg.x1 = 368;
		seg.y0 = 300;
		seg.y1 = 344;
		// seg.y1 = (p_data->prime + (i + 1))->y;
		// my_pixel_put(&lbx->img, (p_data->prime + i)->x, (p_data->prime + i)->y, color);
		// printf("f: %f\n", ((p_data->prime + i)->x) - (int)(p_data->prime + i)->x);
		// printf("d: %d\n", (int)(p_data->prime + i)->x);
		// 
		draw_line(seg, lbx);
		// printf("x: %f\n", (p_data->prime + i)->x);
		// printf("y: %f\n", (p_data->prime + i)->y);
		i++;
	// }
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
