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

void free_coor(t_coordinates *coor)
{
		free(coor->map);
		free(coor->z);
		free(coor);
}
