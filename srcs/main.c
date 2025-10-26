/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:35:49 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 19:50:59 by tarini           ###   ########.fr       */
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

    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <fichier.mfa>\n", argv[0]);
        return 1;
    }
    int i = strlen(argv[1]);
    if (argv[1][i - 1] != 'a' || argv[1][i - 2] != 'f' || argv[1][i - 3] != 'm' || argv[1][i - 4] != '.')
    {
        fprintf(stderr, "Usage with extention mfa only\n");
        return 1;
    }
    bzero(&imgs, sizeof(t_image));
    path = argv[1];
    img_count = scan_and_load_images(path, 640, 480, imgs);
    if (img_count == 0)
    {
        printf("No wallpaper.\n");
        return 0;
    }

    if (start_mlx(img_count, imgs) == 1)
        return 1;
    for (int i = 0; i < img_count; i++)
        free(imgs[i].rgb);
    return 0;
}
