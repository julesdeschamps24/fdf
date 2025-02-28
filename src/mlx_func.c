#include "fdf.h"
#include "libft.h"
#include <fcntl.h>
#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int	key_close_win(int key, void *mlx)
{
	if (key == 65307)
		mlx_loop_end(mlx);
	else
		printf("touche toi: %d\n", key);
	return (0);
}

int	close_win(void *mlx)
{
	mlx_loop_end(mlx);
	return (0);
}

void	my_pixel_put(t_data *img, int x, int y, int color)
{
	char	*dst;

	if (x <= WIDTH && x >= 0 && y <= HEIGHT && y >= 0)
	{
		dst = img->addr + (y * img->line_length + x * (img->bits_per_pixel
					/ 8));
		*(unsigned int *)dst = color;
	}
}
