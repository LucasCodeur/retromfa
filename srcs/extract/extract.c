/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:04:54 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 17:21:46 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"
#include <math.h>

void guess_dims_from_prev(const uint8_t* prev_bytes, size_t prev_len, int bpp, size_t data_size,
                          int* width, int* height, size_t* block_size, char* method) {
    int bytes_per_pixel = (bpp == 15) ? 2 : 3;

    if (prev_len >= 4) {
        uint16_t w16 = prev_bytes[prev_len - 4] | (prev_bytes[prev_len - 3] << 8);
        uint16_t h16 = prev_bytes[prev_len - 2] | (prev_bytes[prev_len - 1] << 8);
        if (w16 > 0 && h16 > 0) {
            *width = w16;
            *height = h16;
            *block_size = w16 * h16 * bytes_per_pixel;
            strcpy(method, "uint16(width,height)");
            return;
        }
    }
    if (prev_len >= 8)
    {
        uint32_t size_bytes = prev_bytes[prev_len - 8] |
                              (prev_bytes[prev_len - 7] << 8) |
                              (prev_bytes[prev_len - 6] << 16) |
                              (prev_bytes[prev_len - 5] << 24);
        uint32_t w = prev_bytes[prev_len - 4] |
                     (prev_bytes[prev_len - 3] << 8) |
                     (prev_bytes[prev_len - 2] << 16) |
                     (prev_bytes[prev_len - 1] << 24);
        if (w > 0)
        {
            uint32_t h = size_bytes / (w * bytes_per_pixel);
            if (h > 0 && h <= 16384) {
                *width = w;
                *height = h;
                *block_size = w * h * bytes_per_pixel;
                strcpy(method, "uint32(size,width)");
                return;
            }
        }
    }
    size_t est_height = data_size / bytes_per_pixel;
    size_t est_width = (size_t)sqrt((double)est_height);
    est_height = est_height / est_width;

    *width = (int)est_width;
    *height = (int)est_height;
    *block_size = *width * *height * bytes_per_pixel;
    strcpy(method, "guessed_from_data");
}

void convert_rgb555_to_rgb888(const uint8_t* src, uint8_t* dst, int width, int height) {
    int idx = 0;
    for (int i = 0; i < width * height; i++) {
        uint16_t pixel = src[i*2] | (src[i*2 + 1] << 8);
        dst[idx++] = ((pixel >> 10) & 0x1F) << 3;
        dst[idx++] = ((pixel >> 5) & 0x1F) << 3;
        dst[idx++] = (pixel & 0x1F) << 3;
    }
}

void copy_rgb888(const uint8_t* src, uint8_t* dst, int width, int height) {
    memcpy(dst, src, width * height * 3);
}

int scan_and_load_images(const char* path, int default_width, int default_height, t_image* imgs) {
    size_t size;
    uint8_t* data = read_file(path, &size);
    if (!data)
    {
        printf("Failed to read file\n");
        return 0;
    }

    size_t sig_positions[MAX_SIGNATURES];
    int sig_count = find_signatures(data, size, sig_positions);
    if (sig_count == 0) { free(data); return 0; }

    int found = 0;
    for (int i = 0; i < sig_count && found < MAX_IMAGES; i++) {
        size_t pos = sig_positions[i];
        int bpp = (memcmp(data + pos, SIG_15, 4) == 0) ? 15 : 24;
        int bytes_per_pixel = (bpp == 15) ? 2 : 3;

        size_t prev_len = (pos >= 8) ? 8 : pos;
        const uint8_t* prev_bytes = data + pos - prev_len;

        size_t max_data_size = size - (pos + 4);
        int width, height;
        size_t block_size;
        char method[64];
        guess_dims_from_prev(prev_bytes, prev_len, bpp, max_data_size, &width, &height, &block_size, method);

        if (width <= 0 || height <= 0) {
            if (default_width > 0 && default_height > 0) {
                width = default_width;
                height = default_height;
                block_size = width * height * bytes_per_pixel;
            } else {
                continue;
            }
        }

        size_t offset = pos + 16;

        imgs[found].width = width;
        imgs[found].height = height;
        imgs[found].bpp = 24;
        imgs[found].rgb = (uint8_t*)malloc(width * height * 3);
        if (!imgs[found].rgb) break;

        if (bpp == 15)
            convert_rgb555_to_rgb888(data + offset, imgs[found].rgb, width, height);
        else
            copy_rgb888(data + offset, imgs[found].rgb, width, height);

        found++;
    }

    free(data);
    return found;
}