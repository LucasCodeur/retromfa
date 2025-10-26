/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:45:14 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 13:10:18 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../.minilibx-linux/mlx.h"
#include "retromfa.h"
#include "myMLX.h"

static int	close_window(t_canvas *canvas)
{
	mlx_destroy_window(canvas->mlx, canvas->win);
	mlx_destroy_display(canvas->mlx);
	free(canvas->mlx);
	exit(0);
}

void draw_image_mlx(t_canvas *canvas, t_image *img)
{
	canvas->img = mlx_new_image(canvas->mlx, img->width, img->height);
	canvas->addr = mlx_get_data_addr(canvas->img, &canvas->bits_per_pixel,
		&canvas->line_length, &canvas->endian);

	for (int y = 0; y < img->height; y++)
	{
		for (int x = 0; x < img->width; x++)
		{
			int idx = (y * img->width + x) * 3;
			int color = (img->rgb[idx] << 16) | (img->rgb[idx + 1] << 8) | img->rgb[idx + 2];
			char *dst = canvas->addr + (y * canvas->line_length + x * (canvas->bits_per_pixel / 8));
			*(unsigned int *)dst = color;
		}
	}
	mlx_put_image_to_window(canvas->mlx, canvas->win, canvas->img, 0, 0);
}
