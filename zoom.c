/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zoom.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 17:01:17 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/05 17:18:03 by talkhati         ###   ########.fr       */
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
		factor = 0.9;
	else if (button == 5)
		factor = 1.1;
	else
		return (0);
	re = map_x(x, d);
	im = map_y(y, d);
	apply_zoom(d, re, im, factor);
	draw_fractal(d);
	return (0);
}
