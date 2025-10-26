/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_sign.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 13:12:18 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 14:44:25 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "retromfa.h"
#include <string.h>

uint8_t* read_rgb555(const uint8_t* data, int width, int height)
{
	int size = width * height * 3;
	uint8_t* img = malloc(size);
	if (!img)
        return NULL;

	for (int i = 0, j = 0; i < width * height * 2; i += 2, j += 3)
    {
		uint16_t pixel = data[i] | (data[i + 1] << 8);
		uint8_t r = ((pixel >> 10) & 0x1F) << 3;
		uint8_t g = ((pixel >> 5) & 0x1F) << 3;
		uint8_t b = (pixel & 0x1F) << 3;
		img[j] = r;
		img[j + 1] = g;
		img[j + 2] = b;
	}
	return img;
}    

uint8_t* read_rgb888(const uint8_t* data, int width, int height)
{
	int size = width * height * 3;
	uint8_t* img = malloc(size);
	if (!img)
        return NULL;
    memcpy(img, data, size);
    return (img);
}
