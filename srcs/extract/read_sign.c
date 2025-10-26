/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_sign.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:12:18 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 18:18:43 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"

void convert_rgb555_to_rgb888(const uint8_t* src, uint8_t* dst, int width, int height)
{
    int idx = 0;
    for (int i = 0; i < width * height; i++)
    {
        uint16_t pixel = src[i*2] | (src[i*2 + 1] << 8);
        dst[idx++] = ((pixel >> 10) & 0x1F) << 3;
        dst[idx++] = ((pixel >> 5) & 0x1F) << 3;
        dst[idx++] = (pixel & 0x1F) << 3;
    }
}

void copy_rgb888(const uint8_t* src, uint8_t* dst, int width, int height)
{
    memcpy(dst, src, width * height * 3);
}

// si c'est rgb555 ca DOIT etre dans ce sens red green blue 
// si c'est 888 ca DOIT etre dans ce sens blue green red