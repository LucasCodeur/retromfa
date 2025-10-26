/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:08:53 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 19:06:52 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "myMLX.h"
#include "retromfa.h"
#include "../../.minilibx-linux/mlx.h"

int close_window(t_canvas *canvas)
{
    for (int i = 0; i < canvas->total_images; i++)
    {
        free(canvas->imgs[i].rgb);
        if (canvas->mlx_imgs[i])
            mlx_destroy_image(canvas->mlx, canvas->mlx_imgs[i]);
    }
    free(canvas->mlx_imgs);
    free(canvas->addrs);
    mlx_destroy_window(canvas->mlx, canvas->win);
    mlx_destroy_display(canvas->mlx);
    free(canvas->mlx);
    exit(0);
}

int key_hook(int keycode, t_canvas *canvas)
{
    if (keycode == ESC)
        close_window(canvas);
    else if (keycode == SPACE)
    {
        canvas->current_image = (canvas->current_image + 1) % canvas->total_images;
        mlx_clear_window(canvas->mlx, canvas->win);
        draw_image_mlx(canvas, canvas->current_image);
    }
    return 0;
}
