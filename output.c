/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 17:00:27 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/01 17:00:32 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../fractoll.h"

int ft_strcmp(char *s1, char *s2)
{
    int i = 0;
    while (s1[i] && s2[i] && s1[i] == s2[i])
        i++;
    return (s1[i] - s2[i]);
}

void print_usage()
{
    printf("Usage: ./fractol [mandelbrot | julia] [optional: julia_cx julia_cy]\n");
    printf("Example: ./fractol mandelbrot\n");
    printf("         ./fractol julia -0.7 0.27015\n");
}

int parse_args(int argc, char **argv, t_data *data)
{
    data->max_iter = 1000;

    if (argc < 2)
        return 0;
    if (ft_strcmp(argv[1], "mandelbrot") == 0)
    {
        data->type = Mandelbrot;
        return 1;
    }
    else if (ft_strcmp(argv[1], "julia") == 0)
    {
        data->type = Julia;
        if (argc == 4)
        {
            data->julia_cx = atof(argv[2]);
            data->julia_cy = atof(argv[3]);
        }
        else
        {
            data->julia_cx = -0.7;
            data->julia_cy = 0.27015;
        }
        return 1;
    }
    return 0;
}
