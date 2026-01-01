/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zoom.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: talkhati <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 17:01:17 by talkhati          #+#    #+#             */
/*   Updated: 2026/01/01 17:01:24 by talkhati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../fractoll.h"

int zoom(int button, int x, int y, t_data *data)
{
    double zoom_factor;
    double re;
    double im;

    if (button == 4)
        zoom_factor = 0.9;
    else if (button == 5) 
        zoom_factor = 1.1;
    else
        return 0;

    re = data->min_re + x * (data->max_re - data->min_re) / WIDTH;
    im = data->min_im + y * (data->max_im - data->min_im) / HEIGHT;

    data->min_re = re + (data->min_re - re) * zoom_factor;
    data->max_re = re + (data->max_re - re) * zoom_factor;
    data->min_im = im + (data->min_im - im) * zoom_factor;
    data->max_im = im + (data->max_im - im) * zoom_factor;

    draw(data);
    return 0;
}
