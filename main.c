/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/31 14:37:55 by talkhati          #+#    #+#             */
/*   Updated: 2025/12/31 14:38:01 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*#include "mlx.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 600

typedef enum e_fractal
{
    Mandelbrot,
    Julia
}   t_fractal;

typedef struct s_data {
    void    *mlx;
    void    *win;
    void    *img;
    char    *addr;
    int     bits_per_pixel;
    int     line_length;
    int     endian;
    double  min_re;
    double  max_re;
    double  min_im;
    double  max_im;
    t_fractal   type;
    int     max_iter;
    double  julia_cx; 
    double  julia_cy;
}              t_data;

int close_window(t_data *data)
{
    mlx_destroy_window(data->mlx, data->win);
    exit(0);
    return (0);
}

int handle_key(int keycode, t_data *data)
{
    if (keycode == 65307) 
        close_window(data);
    return 0;
}

void my_mlx_pixel_put(t_data *data, int x, int y, int color)
{
    char *pixel;

    pixel = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
    *(unsigned int*)pixel = color;
}

int mandelbrot(double cx, double cy, int max_iter)
{
    double zx = 0;
    double zy = 0;
    double tmp;
    int i = 0;

    while (zx * zx + zy * zy < 4 && i < max_iter)
    {
        tmp = zx * zx - zy * zy + cx;
        zy = 2 * zx * zy + cy;
        zx = tmp;
        i++;
    }
    return i;
}

int julia(double zx, double zy, double cx, double cy, int max_iter)
{
    double tmp;
    int i = 0;

    while (zx * zx + zy * zy < 4 && i < max_iter)
    {
        tmp = zx * zx - zy * zy + cx;
        zy = 2 * zx * zy + cy;
        zx = tmp;
        i++;
    }
    return i;
}

int get_color(int i, int max_iter)
{
    if (i == max_iter)
        return 0x000000;
    double t = (double)i / max_iter;
    int r = (int)(9 * (1 - t) * t * t * t * 255);
    int g = (int)(15 * (1 - t) * (1 - t) * t * t * 255);
    int b = (int)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);

    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    if (r < 0) r = 0;
    if (g < 0) g = 0;
    if (b < 0) b = 0;

    return (r << 16) | (g << 8) | b;
}

void draw_mandelbrot(t_data *data)
{
    int x, y;
    double cx, cy;
    int i;
    int color;

    y = 0;
    while (y < HEIGHT)
    {
        x = 0;
        while (x < WIDTH)
        {
            cx = data->min_re + (x / (double)WIDTH) * (data->max_re - data->min_re);
            cy = data->min_im + (y / (double)HEIGHT) * (data->max_im - data->min_im);
            i = mandelbrot(cx, cy, data->max_iter);
            color = get_color(i, data->max_iter);
            my_mlx_pixel_put(data, x, y, color);
            x++;
        }
        y++;
    }
    mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
}

void draw_julia(t_data *data)
{
    int x, y;
    double zx, zy;
    int i;
    int color;

    y = 0;
    while (y < HEIGHT)
    {
        x = 0;
        while (x < WIDTH)
        {
            zx = data->min_re + (x / (double)WIDTH) * (data->max_re - data->min_re);
            zy = data->min_im + (y / (double)HEIGHT) * (data->max_im - data->min_im);
            i = julia(zx, zy, data->julia_cx, data->julia_cy, data->max_iter);
            color = get_color(i, data->max_iter);
            my_mlx_pixel_put(data, x, y, color);
            x++;
        }
        y++;
    }
    mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
}

void draw(t_data *data)
{
    if (data->type == Mandelbrot)
        draw_mandelbrot(data);
    else if (data->type == Julia)
        draw_julia(data);
}

int zoom(int button, int x, int y, t_data *data)
{
    double zoom_factor;
    double re;
    double im;

    if (button == 4)
        zoom_factor = 0.9;
    else if (button == 5) 
        zoom_factor = 1.1;
    else
        return 0;

    re = data->min_re + x * (data->max_re - data->min_re) / WIDTH;
    im = data->min_im + y * (data->max_im - data->min_im) / HEIGHT;

    data->min_re = re + (data->min_re - re) * zoom_factor;
    data->max_re = re + (data->max_re - re) * zoom_factor;
    data->min_im = im + (data->min_im - im) * zoom_factor;
    data->max_im = im + (data->max_im - im) * zoom_factor;

    draw(data);
    return 0;
}

int ft_strcmp(char *s1, char *s2)
{
    int i = 0;
    while (s1[i] && s2[i] && s1[i] == s2[i])
        i++;
    return (s1[i] - s2[i]);
}

void print_usage()
{
    printf("Usage: ./fractol [mandelbrot | julia] [optional: julia_cx julia_cy]\n");
    printf("Example: ./fractol mandelbrot\n");
    printf("         ./fractol julia -0.7 0.27015\n");
}

int parse_args(int argc, char **argv, t_data *data)
{
    data->max_iter = 1000;

    if (argc < 2)
        return 0;
    if (ft_strcmp(argv[1], "mandelbrot") == 0)
    {
        data->type = Mandelbrot;
        return 1;
    }
    else if (ft_strcmp(argv[1], "julia") == 0)
    {
        data->type = Julia;
        if (argc == 4)
        {
            data->julia_cx = atof(argv[2]);
            data->julia_cy = atof(argv[3]);
        }
        else
        {
            data->julia_cx = -0.7;
            data->julia_cy = 0.27015;
        }
        return 1;
    }
    return 0;
}
*/
#include "../fractoll.h"

int main(int argc, char **argv)
{
    t_data data;

    if (!parse_args(argc, argv, &data))
    {
        print_usage();
        return 1;
    }

    data.min_re = -2;
    data.max_re = 1.0;
    data.min_im = -1.5;
    data.max_im = 1.5;

    data.mlx = mlx_init();
    if (!data.mlx)
        return 1;

    data.win = mlx_new_window(data.mlx, WIDTH, HEIGHT, "fractol");
    if (!data.win)
        return 1;

    data.img = mlx_new_image(data.mlx, WIDTH, HEIGHT);
    if (!data.img)
        return 1;

    data.addr = mlx_get_data_addr(data.img,
        &data.bits_per_pixel,
        &data.line_length,
        &data.endian);

    draw(&data);

    mlx_mouse_hook(data.win, zoom, &data);
    mlx_key_hook(data.win, handle_key, &data);
    mlx_hook(data.win, 17, 0, close_window, &data);

    mlx_loop(data.mlx);

    return 0;
}
