#include "error.h"
#include "fdf.h"
#include "libft.h"
#include <fcntl.h>
#include <mlx.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void	manage_height(t_coordinates *coor, int j)
{
	if (j == 1)
	{
		coor->highest = coor->z[j - 1];
		coor->lowest = coor->z[j - 1];
	}
	else
	{
		if (coor->highest < coor->z[j - 1])
			coor->highest = coor->z[j - 1];
		if (coor->lowest > coor->z[j - 1])
			coor->lowest = coor->z[j - 1];
	}
}
