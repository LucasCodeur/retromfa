/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:09:27 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 17:18:08 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "myMLX.h"
#include "retromfa.h"

void init_canvas(t_canvas *canvas, void *mlx, void *win, t_image *imgs, int total_images)
{
    canvas->mlx = mlx;
    canvas->win = win;
    canvas->imgs = imgs;
    canvas->total_images = total_images;
    canvas->current_image = 0;

    canvas->mlx_imgs = malloc(sizeof(void*) * total_images);
    canvas->addrs = malloc(sizeof(char*) * total_images);

    if (!canvas->mlx_imgs || !canvas->addrs) {
        perror("malloc");
        exit(1);
    }

    for (int i = 0; i < total_images; i++)
        canvas->mlx_imgs[i] = NULL;
}

void start_mlx(int img_count, t_image imgs[MAX_IMAGES])
{
    void *mlx = mlx_init();
    void *win = mlx_new_window(mlx, 1200, 1200, "Viewer");

    t_canvas canvas;
    init_canvas(&canvas, mlx, win, imgs, img_count);
    draw_image_mlx(&canvas, canvas.current_image);
    mlx_key_hook(win, key_hook, &canvas);
    mlx_loop(mlx);
}
