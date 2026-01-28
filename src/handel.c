/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handel.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 16:58:01 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/09 15:29:53 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../fractoll.h"
#include "libft.h"

int	close_window(t_data *d)
{
	if (d->img)
		mlx_destroy_image(d->mlx, d->img);
	if (d->win)
		mlx_destroy_window(d->mlx, d->win);
	if (d->mlx)
	{
		mlx_destroy_display(d->mlx);
		free(d->mlx);
	}
	exit(0);
}

int	handle_key(int keycode, t_data *d)
{
	if (keycode == 65307)
		close_window(d);
	return (0);
}

void	my_mlx_pixel_put(t_data *d, int x, int y, int color)
{
	char	*pixel;

	pixel = d->addr + (y * d->line_length
			+ x * (d->bits_per_pixel / 8));
	*(unsigned int *)pixel = color;
}

int	get_color(int i, int max_iter)
{
	double	t;
	int		r;
	int		g;
	int		b;

	if (i == max_iter)
		return (0x000000);
	t = (double)i / max_iter;
	r = (int)(9 * (1 - t) * t * t * t * 255);
	g = (int)(15 * (1 - t) * (1 - t) * t * t * 255);
	b = (int)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);
	return ((r << 16) | (g << 8) | b);
}
