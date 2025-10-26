/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   guess_dims.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 17:31:36 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 17:47:34 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"
#include <math.h>


static int bytes_per_pixel(int bpp)
{
    return (bpp == 15) ? 2 : 3;
}

static int try_uint16_method(const uint8_t* prev_bytes, size_t prev_len, int bpp,
                             int* width, int* height, size_t* block_size, char* method) 
{
    if (prev_len < 4) 
        return 0;

    uint16_t w16 = prev_bytes[prev_len - 4] | (prev_bytes[prev_len - 3] << 8);
    uint16_t h16 = prev_bytes[prev_len - 2] | (prev_bytes[prev_len - 1] << 8);

    if (w16 > 0 && h16 > 0)
    {
        *width = w16;
        *height = h16;
        *block_size = w16 * h16 * bytes_per_pixel(bpp);
        strcpy(method, "uint16(width,height)");
        return 1;
    }
    return 0;
}

static int try_uint32_method(const uint8_t* prev_bytes, size_t prev_len, int bpp, size_t data_size,
                             int* width, int* height, size_t* block_size, char* method)
{
    (void)data_size;
    if (prev_len < 8)
        return 0;

    uint32_t size_bytes = prev_bytes[prev_len - 8] |
                          (prev_bytes[prev_len - 7] << 8) |
                          (prev_bytes[prev_len - 6] << 16) |
                          (prev_bytes[prev_len - 5] << 24);

    uint32_t w = prev_bytes[prev_len - 4] |
                 (prev_bytes[prev_len - 3] << 8) |
                 (prev_bytes[prev_len - 2] << 16) |
                 (prev_bytes[prev_len - 1] << 24);

    if (w == 0)
        return 0;

    uint32_t h = size_bytes / (w * bytes_per_pixel(bpp));
    if (h > 0 && h <= 16384)
    {
        *width = w;
        *height = h;
        *block_size = w * h * bytes_per_pixel(bpp);
        strcpy(method, "uint32(size,width)");
        return 1;
    }
    return 0;
}

static void guess_from_data(size_t data_size, int bpp,
                            int* width, int* height, size_t* block_size, char* method)
{
    size_t est_height = data_size / bytes_per_pixel(bpp);
    size_t est_width = (size_t)sqrt((double)est_height);
    est_height = est_height / est_width;

    *width = (int)est_width;
    *height = (int)est_height;
    *block_size = *width * *height * bytes_per_pixel(bpp);
    strcpy(method, "guessed_from_data");
}

void guess_dims_from_prev(const uint8_t* prev_bytes, size_t prev_len, int bpp, size_t data_size,
                          int* width, int* height, size_t* block_size, char* method)
{
    if (try_uint16_method(prev_bytes, prev_len, bpp, width, height, block_size, method))
        return ;
    if (try_uint32_method(prev_bytes, prev_len, bpp, data_size, width, height, block_size, method))
        return ;
    guess_from_data(data_size, bpp, width, height, block_size, method);
}