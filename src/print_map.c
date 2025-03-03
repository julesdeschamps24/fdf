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
    int dx = abs((int)seg.x1 - (int)seg.x0);
    int dy = abs((int)seg.y1 - (int)seg.y0);
	int steps;
	double Xinc;
	double Yinc;

	if (seg.x0 < seg.x1)
		sx = 1;
	else 
		sx = -1;
	if (seg.y0 < seg.y1)
		sy = 1;
	else 
		sy = -1;
	if(dx > dy)
	{
		steps = dx;
	}
	else
	{
		steps = dy;
	}
	Xinc = dx / (double)steps;
	Yinc = dy / (double)steps;
	double incr;
	if(dx > dy)
		incr = Yinc + 0.5;
	else
		incr = Xinc + 0.5;
	int i = 1;
	// printf("x %f\n", Xinc);
	// printf("y %f\n", Yinc);
	// printf("start y: %d\n", (int)seg.y0);
	// printf("end y:%d\n", (int)seg.y1);
	while ((int)seg.x0 != (int)seg.x1 && (int)seg.y0 != (int)seg.y1)
	{
	// printf("start x: %d\n", (int)seg.x0);
	// printf("end x: %d\n", (int)seg.x1);
		if(dx > dy)
		{
			my_pixel_put(&lbx->img, seg.x0, seg.y0, 0xFFFFFF);
			seg.x0 += sx;
			if((int)incr == i)
			{
				i++;
				seg.y0 += sy;
			}
			incr += Yinc;
		}
		else
		{
			my_pixel_put(&lbx->img, seg.x0, seg.y0, 0xFFFFFF);
			seg.y0 += sy;
			if((int)incr == i)
			{
				i++;
				seg.x0 += sx;
			}
			incr += Xinc;
		}
	}
    mlx_put_image_to_window(lbx->mlx, lbx->win, lbx->img.img, 0, 0);
	// }
    // while ((int)seg.x0 != (int)seg.x1 || (int)seg.y0 != (int)seg.y1)
    // {
        // my_pixel_put(&lbx->img, seg.x0, seg.y0, 0xFFFFFF);
        // my_pixel_put(&lbx->img, seg.x1, seg.y1, 0xFFFFFF);
    // }
	// my_pixel_put(&lbx->img, seg.x0, seg.y0, 0xFFFFFF);
	// mlx_put_image_to_window(lbx->mlx, lbx->win, lbx->img.img, 0, 0);
// 

	// printf("%f\n", big);
	// printf("%f\n", shortest);
		// usleep(10000);
	// printf("sy: %d\n", dy);
	// printf("sx: %d\n", dx);
	// printf("err: %f\n", err);
	// printf("e2: %d\n", e2);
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
			seg.x1 = (p_data->prime + (i + coor->max_x))->x;
			seg.y0 = (p_data->prime + i)->y;
			seg.y1 = (p_data->prime + (i + coor->max_x))->y;
			draw_line(seg, lbx);
			// usleep(100000);
			if((int)j == (int)coor->max_x - 1)
				i += 2;
			else
				i++;
			j++;
		}
		k++;
	}
			// my_pixel_put(&lbx->img, (p_data->prime + i)->x, (p_data->prime + i)->y, color);
			// mlx_put_image_to_window(lbx->mlx, lbx->win, lbx->img.img, 0, 0);
	// {
		// seg.x0 = (p_data->prime + i)->x;
		// seg.x1 = (p_data->prime + (i + 1))->x;
		// seg.y0 = (p_data->prime + i)->y;
		// seg.y1 = (p_data->prime + (i + 1))->y;
		// printf("f: %f\n", ((p_data->prime + i)->x) - (int)(p_data->prime + i)->x);
		// printf("d: %d\n", (int)(p_data->prime + i)->x);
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
