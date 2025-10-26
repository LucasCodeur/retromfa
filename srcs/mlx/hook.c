/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:08:53 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 15:14:40 by tarini           ###   ########.fr       */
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

void load_canvas_images(t_canvas *canvas, void *mlx, t_image imgs[MAX_IMAGES], int total_imgs)
{
	canvas->mlx = mlx;
	canvas->total_imgs = total_imgs;
	canvas->current_img = 0;

	for (int i = 0; i < total_imgs; i++)
	{
		canvas->imgs[i] = mlx_new_image(mlx, imgs[i].width, imgs[i].height);
		canvas->addrs[i] = mlx_get_data_addr(canvas->imgs[i],
			&canvas->bits_per_pixel,
			&canvas->line_length,
			&canvas->endian);
		memcpy(canvas->addrs[i], imgs[i].rgb, imgs[i].width * imgs[i].height * (canvas->bits_per_pixel / 8));
	}

	canvas->width = imgs[0].width;
	canvas->height = imgs[0].height;
}


int key_hook(int keycode, t_canvas *canvas)
{
	if (keycode == ESC)
		close_window(canvas);
	else if (keycode == SPACE)
	{
		canvas->current_img = (canvas->current_img + 1) % canvas->total_imgs;
		printf("Next wallpaper (%d/%d)\n", canvas->current_img + 1, canvas->total_imgs);
		mlx_put_image_to_window(canvas->mlx, canvas->win, canvas->imgs[canvas->current_img], 0, 0);
	}
	return 0;
}
