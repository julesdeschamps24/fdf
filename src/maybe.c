// to print exact color by mixing 3 primals colors
unsigned int	convert_hex(char *str)
{
	unsigned int	result;
	int				i;
	int				value;
	unsigned char	c;

	result = 0;
	i = 0;
	if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
		i = 2;
	while (str[i] != '\0')
	{
		value = 0;
		c = str[i];
		if (c >= '0' && c <= '9')
			value = c - '0';
		else if (c >= 'A' && c <= 'F')
			value = c - 'A' + 10;
		result = result * 16 + value;
		i++;
	}
	return (result);
}

unsigned int	change_color(unsigned char red, unsigned char green,
		unsigned char blue)
{
	unsigned int	color;
	char			str[9];

	ft_sprintf(str, "0x%X%X%X", red, green, blue);
	color = convert_hex(str);
	return (color);
}


	while (x >= y && x < 500 && y < 500 && x > 0 && y > 0)
	{
        my_pixel_put(&img, 250 + x, 250 + y, color);
        my_pixel_put(img, 250 + y, 250 + x, color);
        my_pixel_put(img, 250 - y, 250 + x, color);
        my_pixel_put(img, 250 - x, 250 + y, color);
        my_pixel_put(img, 250 - x, 250 - y, color);
        my_pixel_put(img, 250 - y, 250 - x, color);
        my_pixel_put(img, 250 + y, 250 - x, color);
        my_pixel_put(img, 250 + x, 250 - y, color);

        if (err <= 0)
        {
            y++;
            err += 2 * y + 1;
        }
        if (err > 0)
        {
            x--;
            err -= 2 * x + 1;
        }
	}
