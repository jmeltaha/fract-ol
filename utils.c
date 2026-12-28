#include "fractol.h"

int handle_close(fractol_data *data)
{
    mlx_destroy_window(data->mlx, data->window);
    mlx_destroy_display(data->mlx);
    free(data->mlx);
    exit(0);
    return (0);
}

int key_hook(int keycode, void *param)
{
	fractol_data *data = (fractol_data *)param;
     if (keycode == 65307)
    {
        mlx_destroy_window(data->mlx,data->window);
        mlx_destroy_display(data->mlx);
        exit(0);
    }
	if (keycode == 65361)
   		data->shift_x -= 0.05 / data->zoom;
	if (keycode == 65363)
  		data->shift_x += 0.05 / data->zoom;
	if (keycode == 65362)
    	data->shift_y -= 0.05 / data->zoom;
	if (keycode == 65364)
    	data->shift_y += 0.05 / data->zoom;
	if (data->img.img)
		mlx_destroy_image(data->mlx,data->img.img);
	data->img.img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
    data->img.addr = mlx_get_data_addr(data->img.img,&data->img.bpp, &data->img.line_len, &data->img.endian);
    if (data->fractolType == 1)
        draw_mandelbrot(data);
    if (data->fractolType == 0)
        draw_julia(data);
    return (0);
}

int mouse_hook(int button,int x, int y, fractol_data *data)
{
    (void)x;
    (void)y;
    if (button == 4)
        data->zoom *= 1.2;
    else if (button == 5)
        data->zoom /= 1.2;
    else
        return (0);
    if (data->img.img)
    	mlx_destroy_image(data->mlx, data->img.img);
    data->img.img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
    data->img.addr = mlx_get_data_addr(data->img.img,&data->img.bpp, &data->img.line_len, &data->img.endian);
    if (data->fractolType == 1)
        draw_mandelbrot(data);
    if (data->fractolType == -0)
        draw_julia(data);
    return (0);
}

double	fraction(char *s)
{
	double	frac;
	double	div;

	frac = 0;
	div = 1;
	while (*s >= '0' && *s <= '9')
	{
		frac = frac * 10 + (*s - '0');
		div *= 10;
		s++;
	}
	return (frac / div);
}

double	ft_atof(char *s)
{
	double	res;
	int		sign;

	res = 0;
	sign = 1;
	while ((*s >= 9 && *s <= 13) || *s == ' ')
		s++;
	if (*s == '-' || *s == '+')
		if (*s++ == '-')
			sign = -1;
	while (*s >= '0' && *s <= '9')
		res = res * 10 + (*s++ - '0');
	if (*s == '.')
		res += fraction(++s);
	return (res * sign);
}
