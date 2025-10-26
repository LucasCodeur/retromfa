/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:04:54 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 19:43:28 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"
#include <math.h>

static uint8_t* load_file(const char* path, size_t* out_size)
{
    uint8_t* data = read_file(path, out_size);
    if (!data)
        fprintf(stderr, "Failed to read file: %s\n", path);
    return data;
}

static int find_image_signatures(uint8_t* data, size_t size, size_t* sig_positions)
{
    int sig_count = find_signatures(data, size, sig_positions);
    if (sig_count == 0)
        printf("No signatures found\n");
    return sig_count;
}

static int determine_image_dimensions(const uint8_t* prev_bytes, size_t prev_len, int bpp, 
    size_t max_data_size, int default_width, int default_height, int* width, int* height, 
    size_t* block_size, char* method)
{
    guess_dims_from_prev(prev_bytes, prev_len, bpp, max_data_size, width, height, block_size, method);

    if (*width <= 0 || *height <= 0)
    {
        if (default_width > 0 && default_height > 0)
        {
            *width = default_width;
            *height = default_height;
            *block_size = (*width) * (*height) * ((bpp == 15) ? 2 : 3);
            return 1;
        }
        return 0;
    }
    return 1;
}

static int create_image(t_image* img, uint8_t* data, size_t offset, int width, int height, int bpp)
{
    img->width = width;
    img->height = height;
    img->bpp_origin = bpp;
    img->bpp = 24;
    if (width % 2 == 1 && bpp == 24)
    {
        img->width++;
        width++;
    }
    img->rgb = (uint8_t*)malloc(width * height * 3);
    if (!img->rgb)
        return 0;

    if (bpp == 15)
        convert_rgb555_to_rgb888(data + offset, img->rgb, width, height);
    else
        copy_rgb888(data + offset, img->rgb, width, height);
    return 1;
}

int scan_and_load_images(const char* path, int default_width, int default_height, t_image* imgs)
{
    size_t size;
    uint8_t* data = load_file(path, &size);
    if (!data)
        return 0;
    size_t sig_positions[MAX_SIGNATURES];
    int sig_count = find_image_signatures(data, size, sig_positions);
    if (sig_count == 0)
    {
        free(data);
        return 0;
    }
    int found = 0;
    for (int i = 0; i < sig_count && found < MAX_IMAGES; i++)
    {
        size_t pos = sig_positions[i];
        int bpp = (memcmp(data + pos, SIG_15, 4) == 0) ? 15 : 24;

        size_t prev_len = (pos >= 8) ? 8 : pos;
        const uint8_t* prev_bytes = data + pos - prev_len;
        size_t max_data_size = size - (pos + 4);

        int width, height;
        size_t block_size;
        char method[64];
        if (!determine_image_dimensions(prev_bytes, prev_len, bpp, max_data_size, default_width,
            default_height, &width, &height, &block_size, method))
            continue;

        if (!create_image(&imgs[found], data, pos + 16, width, height, bpp))
            break;

        found++;
    }
    free(data);
    return found;
}
