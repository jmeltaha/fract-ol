#include "fractol.h"

void PrintErrorType(void)
{
    printf("Error Input:  ");
    printf("./fractol mandelbrot\tOR\t");
    printf("./fractol julia real_number imaginary_number\n");
    exit(1);
}

int	ft_strncmp( char *s1,  char *s2)
{
	int	i;

	i = 0;
	while (s1[i] != '\0' && s2[i] != '\0' && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

void check(int ac, char *av[],fractol_data *data)
{
    if (ac == 2 && !ft_strncmp(av[1],"mandelbrot"))
    {  
        data->fractolType = 1;
        return;
    }

    if (ac == 4 && !ft_strncmp(av[1],"julia"))
    {
        data->fractolType = 0;
        data->julia_x = ft_atof(av[2]);
        data->julia_y = ft_atof(av[3]);
        return;
    }

    if (ac == 2 && !ft_strncmp(av[1],"julia"))
    {
        data->fractolType = 0;
        data->julia_x = -0.70176;
        data->julia_y = -0.3842;
        return;
    }
    PrintErrorType();
}

void draw(fractol_data *data)
{
    if (data->fractolType == 1)
        draw_mandelbrot(data);
    if (data->fractolType == -0)
        draw_julia(data);
    else 
        return;
}

int main(int ac,char **av)
{
    fractol_data data;

    data.zoom = 0.7;
    data.shift_x = 0.0;
    data.shift_y = 0.0;

    data.mlx = mlx_init();
    if (data.mlx == NULL)
        return (0);
    data.window = mlx_new_window(data.mlx, WIDTH, HEIGHT, "My Fractol!");     
    if (data.window == NULL)
    {
        mlx_destroy_display(data.mlx);
        free(data.mlx);
        return (0);
    }
    mlx_mouse_hook(data.window, mouse_hook, &data);
    mlx_hook(data.window, 17, 0, handle_close, &data);
    mlx_key_hook(data.window, key_hook, &data);
    data.img.img = mlx_new_image(data.mlx, WIDTH, HEIGHT);
    data.img.addr = mlx_get_data_addr(data.img.img,&data.img.bpp, &data.img.line_len, &data.img.endian);
    check(ac, av,&data);
    draw(&data);
    mlx_loop(data.mlx);
}
