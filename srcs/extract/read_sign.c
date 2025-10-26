/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_sign.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:12:18 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 14:12:03 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"
#include <string.h>

uint8_t* read_rgb555(const uint8_t* data, int width, int height)
{
    int size = width * height * 3;
    uint8_t*	pixels = malloc(sizeof(uint8_t) * size);
    if (!pixels)
	    return (NULL);
    int	i =0;
    int j = 0;
    int	val = 0;
    int	r = 0;
    int g = 0;
    int b = 0;
    while (i < size)
    {
        if (i + 1 >= size)
            break ;
        i += 2;
        val = data[i] | (data[i + 1] << 8);
        r = (val >> 10) & 0x1F;
        g = (val >> 5) & 0x1F;
        b = val & 0x1F;
        pixels[j++] = r * 255 / 31;
        pixels[j++] = g * 255 / 31;
        pixels[j++] = b * 255 / 31;
    }
    int size_of_pixels = j;
    while (size_of_pixels < width * height)
    {
        pixels[j++] = 0;
        pixels[j++] = 0;
        pixels[j++] = 0;
    }
    return (pixels);
}

uint8_t* read_rgb888(const uint8_t* data, int width, int height)
{
    int size = sizeof(uint8_t) * (width * height * 3);
    uint8_t*	pixels = malloc(size);
    if (!pixels)
	    return (NULL);
    memcpy((void *)data, (void *)pixels, size);
    return (pixels);
}
