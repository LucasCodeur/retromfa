/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:09:27 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 19:33:25 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "myMLX.h"
#include "retromfa.h"

static int close_window_without_free(t_canvas *canvas)
{
    int size = sizeof(&canvas->imgs) / sizeof(canvas->imgs[0]);
    for (int i = 0; i < size; i++)
    {
        printf("JE SUIS A %d\n", i);
        if (canvas->imgs != NULL)
        {
            free(canvas->imgs[i].rgb);
            printf("JE FREE");
        }
    }
    mlx_destroy_window(canvas->mlx, canvas->win);
    mlx_destroy_display(canvas->mlx);
    free(canvas->mlx);
    return 1;
}

int init_canvas(t_canvas *canvas, void *mlx, void *win, t_image *imgs, int total_images)
{
    canvas->mlx = mlx;
    canvas->win = win;
    canvas->imgs = imgs;
    canvas->total_images = total_images;
    canvas->current_image = 0;

    canvas->mlx_imgs = malloc(sizeof(void*) * total_images);
    if (!canvas->mlx_imgs)
        return close_window_without_free(canvas);
    canvas->addrs = NULL; //malloc(sizeof(char*) * total_images);
    if (!canvas->addrs)
    {
        free(canvas->mlx_imgs);
        return (close_window_without_free(canvas));
    }
    for (int i = 0; i < total_images; i++)
        canvas->mlx_imgs[i] = NULL;
    return 0;
}

int start_mlx(int img_count, t_image imgs[MAX_IMAGES])
{
    void *mlx = mlx_init();
    void *win = mlx_new_window(mlx, 1200, 1200, "Viewer");

    t_canvas canvas;
    if (init_canvas(&canvas, mlx, win, imgs, img_count) == 1)
        return 1;
    draw_image_mlx(&canvas, canvas.current_image);
    mlx_key_hook(win, key_hook, &canvas);
    mlx_loop(mlx);
    return 0;
}
