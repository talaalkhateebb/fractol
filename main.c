/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/31 14:37:55 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/09 16:16:15 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractoll.h"
#include "libft.h"

static void	print_usage(void)
{
	ft_putstr_fd("Usage: ./fractol mandelbrot\n", 2);
	ft_putstr_fd("       ./fractol julia <cx> <cy>\n", 2);
}

int	main(int argc, char **argv)
{
	t_data	d;

	if (!parse_args(argc, argv, &d))
	{
		print_usage();
		return (1);
	}
	d.mlx = mlx_init();
	if (!d.mlx)
		return (1);
	d.win = mlx_new_window(d.mlx, WIDTH, HEIGHT, "fractol");
	if (!d.win)
		return (close_window(&d), 1);
	d.img = mlx_new_image(d.mlx, WIDTH, HEIGHT);
	if (!d.img)
		return (close_window(&d), 1);
	d.addr = mlx_get_data_addr(d.img,
			&d.bits_per_pixel, &d.line_length, &d.endian);
	draw_fractal(&d);
	mlx_mouse_hook(d.win, zoom, &d);
	mlx_key_hook(d.win, handle_key, &d);
	mlx_hook(d.win, 17, 0, close_window, &d);
	mlx_loop(d.mlx);
	return (0);
}
