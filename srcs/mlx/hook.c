/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:08:53 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 17:35:03 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "myMLX.h"
#include "retromfa.h"
#include "../../.minilibx-linux/mlx.h"

int	close_window(t_canvas *canvas)
{
	mlx_destroy_window(canvas->mlx, canvas->win);
	mlx_destroy_display(canvas->mlx);
	free(canvas->mlx);
	exit(0);
}

int key_hook(int keycode, t_canvas *canvas)
{
    if (keycode == ESC)
        exit(0);
    else if (keycode == SPACE)
    {
        canvas->current_image = (canvas->current_image + 1) % canvas->total_images;
        mlx_clear_window(canvas->mlx, canvas->win);
        draw_image_mlx(canvas, canvas->current_image);
    }
    return 0;
}
