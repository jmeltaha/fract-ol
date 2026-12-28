#include "fractol.h"

int fractals_color(int iter, int max)
{
    if (iter == max)
        return 0x000000;  

    double t = (double)iter / max;

    int r = (int)(38   + t * (242 - 38)); 
    int g = (int)(0    + t * (157 - 0));   
    int b = (int)(27   + t * (235 - 27));
    return (r << 16 | g << 8 | b);
}

int juliaiteration(fractol_data *data,complex_data z, int max_iteration)
{
    int iteration;
    iteration = 0;
    while (iteration < max_iteration)
    {
        if (z.real * z.real + z.imag * z.imag > 4)
            break;
        double tmp = z.real * z.real - z.imag * z.imag + data->julia_x;
        z.imag = 2 * z.real * z.imag + data->julia_y;
        z.real = tmp; 
            iteration++;
    }
    return iteration;
}


void draw_julia(fractol_data *data)
{
    int x;
    int y;
    y = 0;
    complex_data c;
    while (y < HEIGHT)
    {
        x = 0;
        while (x < WIDTH)
        {
            c.real = map_realpart(x,data);
            c.imag = map_imagpart(y,data);
            int iteration = juliaiteration(data,c,MAX_ITER);
            int color = fractals_color(iteration, MAX_ITER);
            put_fractals(&data->img,x,y,color);
            x++;
        }
        y++;
    }
    mlx_put_image_to_window(data->mlx, data->window, data->img.img, 0, 0);
}