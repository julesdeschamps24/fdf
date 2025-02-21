#include "fdf.h"
#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int	key_close_win(int key, void *mlx)
{
	if (key == 65307)
	{
		printf("Jules, ta queue est enorme");
		mlx_loop_end(mlx);
	}
	return (0);
}

int	key_print_key(int key, void *mlx)
{
	(void)mlx;
	printf("touch: %d\n", key);
	return (0);
}

int	close_win(void *mlx)
{
	mlx_loop_end(mlx);
	return (0);
}

int	main(void)
{
	void	*mlx;
	void	*win;

	mlx = mlx_init();
	win = mlx_new_window(mlx, 800, 500, "fdf");
	mlx_hook(win, 17, 0, close_win, mlx);
	mlx_key_hook(win, key_close_win, mlx);
	mlx_key_hook(win, key_print_key, mlx);
	mlx_loop(mlx);
	mlx_destroy_window(mlx, win);
	mlx_destroy_display(mlx);
}
