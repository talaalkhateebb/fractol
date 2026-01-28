/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zoom.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 17:01:17 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:54 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../fractoll.h"
#include "libft.h"

void	apply_zoom(t_data *d, double re, double im, double factor)
{
	d->min_re = re + (d->min_re - re) * factor;
	d->max_re = re + (d->max_re - re) * factor;
	d->min_im = im + (d->min_im - im) * factor;
	d->max_im = im + (d->max_im - im) * factor;
}

int	zoom(int button, int x, int y, t_data *d)
{
	double	factor;
	double	re;
	double	im;

	if (button == 4)
	{
		factor = 0.9;
		d->max_iter += 1;
	}
	else if (button == 5)
	{
		factor = 1.1;
		d->max_iter -= 1;
	}
	else
		return (0);
	re = map_x(x, d);
	im = map_y(y, d);
	apply_zoom(d, re, im, factor);
	draw_fractal(d);
	return (0);
}

double	ft_atof(t_data *f, const char *str)
{
	f->sign = 1;
	f->decimal = 0;
	f->div = 1;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			f->sign = -1;
		str++;
	}
	f->result = ft_atoi(str);
	while (*str >= '0' && *str <= '9')
		str++;
	if (*str == '.')
	{
		str++;
		while (*str >= '0' && *str <= '9')
		{
			f->decimal = f->decimal * 10 + (*str - '0');
			f->div *= 10;
			str++;
		}
	}
	return (f->sign * (f->result + (f->decimal / f->div)));
}
