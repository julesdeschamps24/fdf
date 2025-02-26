#include "error.h"
#include "fdf.h"
#include "libft.h"
#include <fcntl.h>
#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void	read_map(t_coordinates *coor, int fd, int *bytes_read, int *size)
{
	char	buf[65536];
	char	*tmp_map;

	while (*bytes_read == 65535)
	{
		*(bytes_read) = read(fd, buf, 65535);
		if (*bytes_read == -1)
			return ;
		buf[*bytes_read] = '\0';
		tmp_map = ft_strjoin_with_size(coor->map, *size, buf, *bytes_read);
		*size += *bytes_read;
		if (coor->map != NULL)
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
}

static void	get_full_path(t_coordinates *coor, int fd)
{
	int	bytes_read;
	int	size;

	size = 0;
	coor->valid = true;
	coor->max_x = 0;
	coor->max_y = 0;
	coor->map = NULL;
	bytes_read = 65535;
	read_map(coor, fd, &bytes_read, &size);
	if (bytes_read < 0 || coor->map == NULL)
	{
		if (bytes_read < 0)
		{
			free(coor->map);
			write(2, READ_ERROR_MSG, 26);
		}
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
	close(fd);
	return (coor);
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
	return (coor);
}
