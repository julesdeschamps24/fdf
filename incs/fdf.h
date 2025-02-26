#ifndef FDF_H
# define FDF_H

# include "math.h"
# include <stdbool.h>
# include <stddef.h>
# include <stdio.h>

#define WIDTH 500  
#define LENGTH 500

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
	unsigned int	color;
	unsigned char	red;
	unsigned char	green;
	unsigned char	blue;
}					t_color;

typedef struct s_iso
{
	int x;
	int y;
}			t_iso;

typedef struct s_prime_data
{
	t_iso *prime;
	t_iso *scaled;
	int max_x;
	int min_x;
	int max_y;
	int min_y;
	int width;
	int height;
	int scale_x;
	int scale_y;
	int f_scale;
	int offset_x;
	int offset_y;
	int size;
} t_prime_data;


//init 3d juste a changer int en float
typedef struct s_point
{
	int			x;
	int			y;
	int			z;
	int				size;
}					t_point;

typedef struct s_coordintes
{
	char			*map;
	int				*z;
	size_t			max_z;
	size_t			max_x;
	size_t			max_y;
	int				highest;
	int				lowest;
	bool			valid;
}					t_coordinates;

// error
void				arg_num(int ac);
void				map_error(int fd, int br, t_coordinates *coor);
void				memory_fail(void);

// mlx_func
int					key_close_win(int key, void *mlx);
int					close_win(void *mlx);
void				my_pixel_put(t_data *img, int x, int y, int color);

// parsing
t_coordinates		*map_parse(char *av);
void				init_coor(t_coordinates *coor);
void				manage_height(t_coordinates *coor, int j);

// free
void				free_coor(t_coordinates *coor);

//conversion 
t_point	*init_three_dim(t_coordinates *coor);

#endif
