
#ifndef FRACTOL_H
# define FRACTOL_H

# include <mlx.h>
# include <stdlib.h>
# include <stdio.h>
#include <string.h>
# include <math.h>
#include "mlx.h"
#include <X11/keysym.h>

# define WIDTH 900
# define HEIGHT 700
# define MAX_ITER 100

typedef struct s_image
{
    void    *img;        
    char    *addr;       
    int     bpp;         
    int     line_len;    
    int     endian;      
}	t_img;

typedef struct s_data
{
	void	*mlx;
	void	*window;
	int     fractolType; // 1 = mandelbrot, 2 = julia
    double  julia_x;
    double  julia_y;
	double zoom;
	double shift_x;
	double shift_y;
	t_img img;
}	fractol_data;

typedef struct f_data
{

	double real;
	double imag;

} complex_data;

int	ft_strncmp( char *s1,  char *s2);
int	ft_atoi(char *nptr);
int handle_input(int keysys, fractol_data *data);
int handle_close(fractol_data *data);
int mandelbrotiteration(complex_data c, int max_iteration);
double map_realpart(int x,fractol_data *data);
double map_imagpart(int y, fractol_data *data);
int fractals_color(int iter, int max);
void put_fractals(t_img *img, int x, int y, int color);
void draw_mandelbrot(fractol_data *data);
int mouse_hook(int button,int x,int y ,fractol_data *data);
int key_hook(int keycode, void *param);
int juliaiteration(fractol_data *data,complex_data z, int max_iteration);
void draw_julia(fractol_data *data);
double	fraction(char *s);
double	ft_atof(char *s);
#endif
