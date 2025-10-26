/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   retromfa.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:58:39 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 15:01:40 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RETROMFA_H
#define RETROMFA_H

# include <stdio.h>
# include <stdlib.h>
# include <stdint.h>
# include <string.h>
# include <sys/stat.h>
# include <stdbool.h>

# define SIG_15 "\x06\x10\x00\x00"
# define SIG_24 "\x04\x10\x00\x00"
# define MAX_IMAGES 5
# define MAX_SIGNATURES 10000

typedef struct s_image
{
	int width;
	int height;
	int bpp;
	uint8_t *rgb;
} t_image;

typedef struct s_guess_result
{
    int width;
    int height;
    size_t block_size;
    const char *method;
} t_guess_result;

uint8_t*    read_rgb555(const uint8_t* data, int width, int height);
uint8_t*    read_rgb888(const uint8_t* data, int width, int height);
uint8_t*    read_file(const char* path, size_t* size_out);
int         find_signatures(const uint8_t* data, size_t size, size_t* positions);
int         scan_and_load_images(const char* path, int default_w, int default_h, t_image imgs[MAX_IMAGES]);

#endif