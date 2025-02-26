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

static void	manage_hexa(t_coordinates *coor, size_t **i)
{
	++(**i);
	while (coor->map[**i] != ' ')
		++(**i);
	++(**i);
}

static size_t	count_x(t_coordinates *coor, size_t *i)
{
	size_t	x;

	x = 0;
	if (ft_strncmp(",0x", &coor->map[*i], 3) == 0)
		manage_hexa(coor, &i);
	while (coor->map[*i] && coor->map[*i] != '\n')
	{
		while (coor->map[*i] && coor->map[*i] == ' ')
			(*i)++;
		while (coor->map[*i] != '\n' && coor->map[*i] != ' ')
			(*i)++;
		if (coor->map[*i - 1] == ' ' && coor->map[*i] == '\n')
			break ;
		x++;
	}
	return (x);
}

static void	atoi_z(t_coordinates *coor, size_t *i, size_t *j)
{
	int	sign;
	int	nb;

	sign = 1;
	nb = 0;
	if (ft_strncmp(",0x", &coor->map[*i], 3) == 0)
		manage_hexa(coor, &i);
	while ((coor->map[*i] >= 9 && coor->map[*i] <= 13) || coor->map[*i] == 32)
		++(*i);
	if (coor->map[*i] == '+' || coor->map[*i] == '-')
	{
		if (coor->map[*i] == '-')
			sign *= -1;
		++(*i);
	}
	while (coor->map[*i] >= '0' && coor->map[*i] <= '9')
	{
		nb = (nb * 10) + (coor->map[*i] - '0');
		++(*i);
	}
	nb *= sign;
	coor->z[*j] = nb;
	++(*j);
}

static void	extract_z(t_coordinates *coor)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	coor->max_z = coor->max_x * coor->max_y;
	coor->z = malloc(sizeof(int) * coor->max_z);
	if (!coor->z)
	{
		write(2, MEM_ALLOC_MSG, sizeof(MEM_ALLOC_MSG));
		coor->valid = false;
		return ;
	}
	while (j < coor->max_z)
	{
		if (coor->map[i] != '\n' && coor->map[i] != ' ')
		{
			atoi_z(coor, &i, &j);
			manage_height(coor, j);
		}
		i++;
	}
}

void	init_coor(t_coordinates *coor)
{
	size_t	i;
	size_t	x;

	i = 0;
	x = 0;
	while (coor->map[i])
	{
		if (coor->max_y == 0 && coor->map[i] != '\n')
			coor->max_x = count_x(coor, &i);
		x = count_x(coor, &i);
		if (coor->map[i] == '\n')
			coor->max_y++;
		if (coor->max_x != x && coor->max_y > 1)
		{
			write(2, INVALID_MAP_MSG, 12);
			coor->valid = false;
			return ;
		}
		i++;
	}
	extract_z(coor);
}
