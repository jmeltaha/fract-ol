#include "fractol.h"

int mandelbrotiteration(complex_data c, int max_iteration)
{   
    complex_data z;

    z.real = 0.0;
    z.imag = 0.0;
    int iteration = 0;

    while (iteration < max_iteration)
    {
        if (z.real * z.real + z.imag * z.imag > 4 )
            break;

        double tmp = z.real * z.real - z.imag * z.imag + c.real;
        z.imag = 2 * z.real * z.imag + c.imag;
        z.real = tmp;
        iteration++;
    }
    return iteration;
}

double map_realpart(int x,fractol_data *data)
{
    return ((x - WIDTH / 2.0) / (data->zoom * (WIDTH / 2.0)) + (data->shift_x) );
}

double map_imagpart(int y, fractol_data *data)
{
    return ((y - HEIGHT / 2.0) / (data->zoom * (HEIGHT / 2.0)) + (data->shift_y));
}


void put_fractals(t_img *img, int x, int y, int color)
{
    char *pixel;
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return;

    pixel = img->addr + (y * img->line_len + x * (img->bpp / 8));
    *(unsigned int *)pixel = color;
}

void draw_mandelbrot(fractol_data *data)
{
    int x;
    int y;
    complex_data c;
    y = 0;
    while (y < HEIGHT)
    {
        x = 0;
        while (x < WIDTH)
        {
            c.real = map_realpart(x,data);
            c.imag = map_imagpart(y,data);
            int iteration = mandelbrotiteration(c,MAX_ITER);
            int color = fractals_color(iteration, MAX_ITER);
            put_fractals(&data->img,x,y,color);
            x++; 
        }
        y++;
    }
     mlx_put_image_to_window(data->mlx, data->window, data->img.img, 0, 0);
}