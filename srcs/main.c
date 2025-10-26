/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:35:49 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 18:32:30 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"
#include <../.minilibx-linux/mlx.h>
#include "myMLX.h"

int main(int argc, char *argv[])
{
    const char *path;
    t_image imgs[MAX_IMAGES];
    int img_count;

    if (argc < 2)
    {
        printf("Usage: %s <fichier.bin>\n", argv[0]);
        return 1;
    }

    path = argv[1];
    img_count = scan_and_load_images(path, 640, 480, imgs);

    if (img_count == 0)
    {
        printf("No wallpaper.\n");
        return 0;
    }

    start_mlx(img_count, imgs);
    for (int i = 0; i < img_count + 20; i++)
        free(imgs[i].rgb);

    return 0;
}
