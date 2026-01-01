/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 16:55:22 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/01 17:30:55 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fractoll.h"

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
