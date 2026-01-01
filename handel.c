/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handel.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 16:58:01 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/01 16:58:03 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../fractoll.h"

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
