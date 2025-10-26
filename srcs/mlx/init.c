/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:09:27 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 13:10:11 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "myMLX.h"
#include "retromfa.h"

static void init_canvas(t_canvas *canvas, int width, int height)
{
	canvas->mlx = mlx_init();
	canvas->win = mlx_new_window(canvas->mlx, width, height, "Image Viewer");
	canvas->width = width;
	canvas->height = height;
	canvas->current_img = 0;
	canvas->total_imgs = 0;
}

start_mlx(int img_count, t_image *imgs)
{
    t_canvas canvas;

    init_canvas(&canvas, 1600, 1200);
	canvas.total_imgs = img_count;
	draw_image_mlx(&canvas, &imgs[0]);
	mlx_key_hook(canvas.win, key_hook, &canvas);
	mlx_loop(canvas.mlx);
}

