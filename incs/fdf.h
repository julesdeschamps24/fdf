#ifndef FDF_H
# define FDF_H

# include <stdio.h>
#include <stdbool.h>

typedef struct s_data
{
	void			*img;
	char			*addr;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
}					t_data;

typedef struct s_color
{
	unsigned int 	color;
	unsigned char	red;
	unsigned char	green;
	unsigned char	blue;
}					t_color;

typedef struct s_coordintes
{
		char	*map;
		int x;
		int y;
		int max_x;
		int max_y;
		bool valid;
} 		t_coordinates;

//error
void	arg_num(int ac);
void 	map_error(int fd, int br, t_coordinates *coor);
void 	memory_fail(void);

//mlx_func
int	key_close_win(int key, void *mlx);
int	close_win(void *mlx);
void	my_pixel_put(t_data *img, int x, int y, int color);

//parsing
t_coordinates	*map_parse(char *av);
void	init_coor(t_coordinates *coor);

#endif
