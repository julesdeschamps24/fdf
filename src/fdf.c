#include "fdf.h"
#include "libft.h"
#include <fcntl.h>
#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// ouverture en o_RDONLY

// toujours penser aux protections

int	main(int ac, char **av)
{
	void			*mlx;
	void			*win;
	t_data			img;
	t_coordinates	*coor;
	unsigned int	color;

	arg_num(ac);
	coor = map_parse(av[1]);
	if (!coor)
		return (1);
	color = 0xD89CF6;
	mlx = mlx_init();
	win = mlx_new_window(mlx, 500, 500, "fdf");
	img.img = mlx_new_image(mlx, 500, 500);
	img.addr = mlx_get_data_addr(img.img, &img.bits_per_pixel, &img.line_length,
			&img.endian);
	mlx_hook(win, 17, 0, close_win, mlx);
	mlx_key_hook(win, key_close_win, mlx);
	mlx_put_image_to_window(mlx, win, img.img, 0, 0);
	mlx_loop(mlx);
	free(coor);
	mlx_destroy_image(mlx, img.img);
	mlx_destroy_window(mlx, win);
	mlx_destroy_display(mlx);
	free(mlx);
}
