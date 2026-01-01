/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractoll.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 17:06:46 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/01 17:06:50 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef FRACTOLL_H
# define FRACTOLL_H
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <math.h>
# include <pthread.h>
# include "mlx.h"

# define WIDTH 800
# define HEIGHT 600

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

int close_window(t_data *data);
int handle_key(int keycode, t_data *data);
void my_mlx_pixel_put(t_data *data, int x, int y, int color);
int mandelbrot(double cx, double cy, int max_iter);
int julia(double zx, double zy, double cx, double cy, int max_iter);
int get_color(int i, int max_iter);
void draw_mandelbrot(t_data *data);
void draw_julia(t_data *data);
void draw(t_data *data);
int zoom(int button, int x, int y, t_data *data);
int ft_strcmp(char *s1, char *s2);
int parse_args(int argc, char **argv, t_data *data);
void print_usage();

#endif
