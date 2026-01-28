/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 17:00:27 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/18 15:58:15 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../fractoll.h"
#include "libft.h"

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

static int	is_valid_float(t_data *data, char *s)
{
	data->i = 0;
	data->dot_seen = 0;
	data->digit_seen = 0;
	if (!s || !s[0])
		return (0);
	if (s[data->i] == '+' || s[data->i] == '-')
		data->i++;
	if (!s[data->i])
		return (0);
	while (s[data->i])
	{
		if (s[data->i] >= '0' && s[data->i] <= '9')
			data->digit_seen = 1;
		else if (s[data->i] == '.')
		{
			if (data->dot_seen)
				return (0);
			data->dot_seen = 1;
		}
		else
			return (0);
		data->i++;
	}
	return (data->digit_seen);
}

static int	parse_julia(int argc, char **argv, t_data *data)
{
	double	cx;
	double	cy;

	data->type = Julia;
	if (argc != 4)
	{
		ft_putstr_fd("Error: Julia requires 2 parameters\n", 2);
		return (0);
	}
	if (!is_valid_float(data, argv[2]) || !is_valid_float(data, argv[3]))
	{
		ft_putstr_fd("Error: Invalid number format\n", 2);
		return (0);
	}
	cx = ft_atof(data, argv[2]);
	cy = ft_atof(data, argv[3]);
	if (cx <= -2.0 || cx >= 2.0 || cy <= -2.0 || cy >= 2.0)
	{
		ft_putstr_fd("Error: Julia parameters must be between -2 and 2\n", 2);
		return (0);
	}
	data->julia_cx = cx;
	data->julia_cy = cy;
	return (1);
}

int	parse_args(int argc, char **argv, t_data *data)
{
	double	size;

	size = (double) HEIGHT / (double)WIDTH;
	data->max_iter = 80;
	data->min_re = -2.0;
	data->max_re = 2.0;
	data->min_im = -2.0 * size;
	data->max_im = 2.0 * size;
	if (argc < 2)
		return (0);
	if (ft_strcmp(argv[1], "mandelbrot") == 0)
	{
		data->type = Mandelbrot;
		return (1);
	}
	else if (ft_strcmp(argv[1], "julia") == 0)
		return (parse_julia(argc, argv, data));
	return (0);
}
