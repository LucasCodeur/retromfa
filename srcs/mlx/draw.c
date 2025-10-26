/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:45:14 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 20:32:10 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../.minilibx-linux/mlx.h"
#include "retromfa.h"
#include "myMLX.h"

void draw_image_mlx(t_canvas *canvas, int index)
{
    t_image *img;

    if (index < 0 || index >= canvas->total_images)
        return;
 
    img = &canvas->imgs[index];

    if (!img->rgb || img->width <= 0 || img->height <= 0)
        return;

    if (!canvas->mlx_imgs[index])
	{
        canvas->mlx_imgs[index] = mlx_new_image(canvas->mlx, img->width, img->height);
		if (canvas->mlx_imgs[index] == NULL)
			return ;
        canvas->addrs[index] = mlx_get_data_addr(canvas->mlx_imgs[index], &canvas->bits_per_pixel,
                                                 &canvas->line_length, &canvas->endian);
        for (int y = 0; y < img->height; y++)
		{
            for (int x = 0; x < img->width; x++)
			{
                int idx = (y * img->width + x) * 3;
				int color;
				if (canvas->imgs->bpp_origin == 24)
                	color = (img->rgb[idx + 2] << 16) | (img->rgb[idx + 1] << 8) | img->rgb[idx];
				else
					color = (img->rgb[idx] << 16) | (img->rgb[idx + 1] << 8) | img->rgb[idx + 2];
                char *dst = canvas->addrs[index] + (y * canvas->line_length + x * (canvas->bits_per_pixel / 8));
                *(unsigned int *)dst = color;
            }
        }
    }

    mlx_put_image_to_window(canvas->mlx, canvas->win, canvas->mlx_imgs[index], 0, 0);
}