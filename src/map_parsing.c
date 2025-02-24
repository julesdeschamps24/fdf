#include "error.h"
#include "fdf.h"
#include "libft.h"
#include <fcntl.h>
#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void	read_map(t_coordinates *coor, int fd, int *bytes_read)
{
	char	buf[4096];
	char	*tmp_map;

	while (*bytes_read == 4095)
	{
		*(bytes_read) = read(fd, buf, 4095);
		if (*bytes_read == -1)
		{
			free(coor->map);
			return ;
		}
		buf[*bytes_read] = '\0';
		tmp_map = ft_strjoin(coor->map, buf);
		free(coor->map);
		if (tmp_map == NULL)
		{
			coor->map = NULL;
			return ;
		}
		coor->map = strdup(tmp_map);
		free(tmp_map);
		if (coor->map == NULL)
			return ;
	}
	close(fd);
}

static void	get_full_path(t_coordinates *coor, int fd)
{
	int	bytes_read;

	coor->valid = true;
	coor->max_x = 0;
	coor->max_y = 0;
	coor->map = calloc(1, 1);
	bytes_read = 4095;
	read_map(coor, fd, &bytes_read);
	if (bytes_read < 0 || coor->map == NULL)
	{
		if (bytes_read < 0)
			write(2, READ_ERROR_MSG, 26);
		if (coor->map == NULL)
			write(2, MEM_ALLOC_MSG, 26);
		coor->valid = false;
		return ;
	}
}

static t_coordinates	*check_map(char *av)
{
	t_coordinates	*coor;
	int				fd;

	fd = open(av, O_RDONLY);
	if (fd < 0)
	{
		write(2, INVALID_MAP_MSG, 12);
		return (NULL);
	}
	coor = malloc(sizeof(t_coordinates) * 1);
	if (!coor)
	{
		write(2, MEM_ALLOC_MSG, 26);
		return (NULL);
	}
	get_full_path(coor, fd);
	if (coor->valid == false)
	{
		free(coor);
		return (NULL);
	}
	return (coor);
}

static int	count_x(t_coordinates *coor, int *i)
{
	int	x;

	x = 0;
	while (coor->map[*i] != '\n')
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

static void	init_coor(t_coordinates *coor)
{
	int	i;
	int	x;

	i = 0;
	x = 0;
	printf("%s\n", coor->map);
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
}

t_coordinates	*map_parse(char *av)
{
	t_coordinates	*coor;

	coor = check_map(av);
	if (!coor)
		return (NULL);
	init_coor(coor);
	if (coor->valid == false)
	{
		free(coor->map);
		free(coor);
		return (NULL);
	}
	free(coor->map);
	return (coor);
}
