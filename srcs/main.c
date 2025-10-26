/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:35:49 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 13:11:06 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"
#include <../.minilibx-linux/mlx.h>
#include "myMLX.h"

static start_mlx(int img_count, t_image *imgs)
{
    t_canvas canvas;

    init_canvas(&canvas, 1600, 1200);
	canvas.total_imgs = img_count;
	draw_image_mlx(&canvas, &imgs[0]);
	mlx_key_hook(canvas.win, key_hook, &canvas);
	mlx_loop(canvas.mlx);

}

int main(int argc, char* argv[])
{
    const char* path;
	int         default_w;
	int         default_h;
    t_image     imgs[MAX_IMAGES];
	int         img_count;
    t_canvas    canvas;

	if (argc < 4)
    {
		printf("Usage : %s <fichier.bin> <width> <height> [--verbose]\n", argv[0]);
		return 1;
	}

	path = argv[1];
	default_w = atoi(argv[2]);
	default_h = atoi(argv[3]);
	img_count = scan_and_load_images(path, default_w, default_h, imgs);

	if (img_count == 0)
    {
		printf("No wallpaper.\n");
		return 0;
	}

    start_mlx(img_count, &imgs);
	for (int i = 0; i < img_count; i++)
		free(imgs[i].rgb);
	return 0;
}