/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:04:54 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 14:53:51 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"

static int load_images(int default_w, int default_h, size_t size,
    uint8_t *data, t_image imgs[MAX_IMAGES], size_t sig_positions[MAX_SIGNATURES],
    int sig_count)
{
    int loaded = 0;

    for (int i = 0; i < sig_count && loaded < MAX_IMAGES; i++)
    {
        size_t pos = sig_positions[i];
        int bpp = 0;
        int bytes_per_pixel = 0;
        uint8_t* img_data = NULL;
        size_t offset;
        size_t block_size;

        if (memcmp(data + pos, SIG_15, 4) == 0)
        {
            bpp = 15;
            bytes_per_pixel = 2;
        }
        else
        {
            bpp = 24;
            bytes_per_pixel = 3;
        }
        if (default_w == 0 || default_h == 0)
            continue;
        offset = pos + 16;
        block_size = (size_t)default_w * (size_t)default_h * (size_t)bytes_per_pixel;
        if (offset + block_size > size)
            continue;
        if (bpp == 15)
            img_data = read_rgb555(data + offset, default_w, default_h);
        else
            img_data = read_rgb888(data + offset, default_w, default_h);
        if (img_data == NULL)
            continue;
        imgs[loaded].width  = default_w;
        imgs[loaded].height = default_h;
        imgs[loaded].bpp    = bpp;
        imgs[loaded].rgb    = img_data;
        printf("Image %d extraite à 0x%08zX (%d bpp)\n", loaded + 1, pos, bpp);
        loaded++;
    }
    return loaded;
}

int scan_and_load_images(const char* path, int default_w, int default_h, t_image imgs[MAX_IMAGES])
{
	size_t size;
	uint8_t* data;
    int sig_count;
    size_t sig_positions[MAX_SIGNATURES];
    int loaded;
    
    data = read_file(path, &size);
	if (!data)
        return 0;

    sig_count = find_signatures(data, size, sig_positions);
	printf("Found %d signature(s)\n", sig_count);

	if (sig_count == 0)
        return 0;

	loaded = 0;

	for (int i = 0; i < sig_count && loaded < MAX_IMAGES; i++)
        loaded = load_images(default_h, default_w, size, data, imgs, sig_positions, sig_count);
	free(data);
	return loaded;
}