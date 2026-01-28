/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractoll.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 17:06:46 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:21 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
/*#ifndef FRACTOLL_H
# define FRACTOLL_H
# include <stdlib.h>
# include <stdio.h>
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
}	t_fractal;

typedef struct s_data
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	double	min_re;
	double	max_re;
	double	min_im;
	double	max_im;
	int		max_iter;
	double	julia_cx;
	double	julia_cy;
	t_fractal	type;
}	t_data;

int		close_window(t_data *data);
int		handle_key(int keycode, t_data *data);
void	my_mlx_pixel_put(t_data *data, int x, int y, int color);
double	map_x(int x, t_data *d);
double	map_y(int y, t_data *d);
int		fractal_iter(double zx, double zy, t_data *d);
void	draw_pixel(int x, int y, t_data *d);
void	draw_fractal(t_data *d);
int		get_color(int i, int max_iter);
void	apply_zoom(t_data *d, double re, double im, double factor);
int		zoom(int button, int x, int y, t_data *data);
int		ft_strcmp(char *s1, char *s2);
int		parse_args(int argc, char **argv, t_data *data);

#endif*/
#ifndef FRACTOLL_H
# define FRACTOLL_H

# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <unistd.h>
# include <math.h>
# include <pthread.h>
# include <ctype.h>
# include "mlx.h"

# define WIDTH 800
# define HEIGHT 600

typedef enum e_fractal
{
	Mandelbrot,
	Julia
}	t_fractal;

typedef struct s_data
{
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			i;
	int			dot_seen;
	int			digit_seen;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
	double		min_re;
	double		max_re;
	double		min_im;
	double		max_im;
	int			max_iter;
	double		julia_cx;
	double		julia_cy;
	int			sign;
	double		result;
	double		decimal;
	double		div;
	t_fractal	type;
}	t_data;

int		close_window(t_data *data);
int		handle_key(int keycode, t_data *data);
void	my_mlx_pixel_put(t_data *data, int x, int y, int color);
double	map_x(int x, t_data *data);
double	map_y(int y, t_data *data);
double	ft_atof(t_data *f, const char *str);
int		fractal_iter(double zx, double zy, t_data *data);
void	draw_pixel(int x, int y, t_data *data);
void	draw_fractal(t_data *data);
int		get_color(int iter, int max_iter);
void	apply_zoom(t_data *data, double re, double im, double factor);
int		zoom(int button, int x, int y, t_data *data);
int		ft_strcmp(char *s1, char *s2);
int		parse_args(int argc, char **argv, t_data *data);

#endif
