/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:09:27 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 20:29:10 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "myMLX.h"
#include "retromfa.h"

static int close_window_without_free(t_canvas *canvas)
{
    for (int i = 0; i < canvas->total_images; i++)
    {
        if (canvas->imgs[i].rgb != NULL)
        {
            free(canvas->imgs[i].rgb);
            canvas->imgs[i].rgb = NULL;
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
    canvas->addrs = malloc(sizeof(char*) * total_images);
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
    if (!mlx)
        return 1;
    void *win = mlx_new_window(mlx, 1200, 1200, "Viewer");
    if (!win)
    {
        mlx_destroy_display(mlx);
        free (mlx);
        return 1;
    }

    t_canvas canvas;
    if (init_canvas(&canvas, mlx, win, imgs, img_count) == 1)
    {
        mlx_destroy_window(mlx, win);
        mlx_destroy_display(mlx);
        free (mlx);
        return 1;
    }
    draw_image_mlx(&canvas, canvas.current_image);
    mlx_key_hook(win, key_hook, &canvas);
    mlx_loop(mlx);
    return 0;
}
