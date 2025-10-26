/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:08:53 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 14:04:37 by tarini           ###   ########.fr       */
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
		close_window(canvas);
	else if (keycode == SPACE)
	{
		canvas->current_img = (canvas->current_img + 1) % canvas->total_imgs;
		printf("Next wallpaper (%d/%d)\n", canvas->current_img + 1, canvas->total_imgs);
	}
	return 0;
}