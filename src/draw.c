/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 16:55:22 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/06 14:33:14 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractoll.h"
#include "libft.h"

double	map_x(int x, t_data *d)
{
	return (d->min_re + (x / (double)WIDTH) * (d->max_re - d->min_re));
}

double	map_y(int y, t_data *d)
{
	return (d->min_im + (y / (double)HEIGHT) * (d->max_im - d->min_im));
}

int	fractal_iter(double zx, double zy, t_data *d)
{
	double	tmp;
	int		i;

	i = 0;
	while (zx * zx + zy * zy < 4 && i < d->max_iter)
	{
		tmp = zx * zx - zy * zy + d->julia_cx;
		zy = 2 * zx * zy + d->julia_cy;
		zx = tmp;
		i++;
	}
	return (i);
}

void	draw_pixel(int x, int y, t_data *d)
{
	double	zx;
	double	zy;
	int		i;

	if (d->type == Mandelbrot)
	{
		zx = 0;
		zy = 0;
		d->julia_cx = map_x(x, d);
		d->julia_cy = map_y(y, d);
	}
	else
	{
		zx = map_x(x, d);
		zy = map_y(y, d);
	}
	i = fractal_iter(zx, zy, d);
	my_mlx_pixel_put(d, x, y, get_color(i, d->max_iter));
}

void	draw_fractal(t_data *d)
{
	int	x;
	int	y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			draw_pixel(x, y, d);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(d->mlx, d->win, d->img, 0, 0);
}
