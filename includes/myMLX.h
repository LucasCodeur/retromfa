/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   myMLX.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:47:04 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 15:13:58 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MYMLX_H
#define MYMLX_H

# define WIN_W 800
# define WIN_H 600
# define ESC 65307
# define SPACE 32

# include "retromfa.h"
# include "../.minilibx-linux/mlx.h"

typedef struct
{
	void *mlx;
	void *win;
	void *imgs[MAX_IMAGES];
	char *addrs[MAX_IMAGES];
	int bits_per_pixel;
	int line_length;
	int endian;
	int width;
	int height;
	int current_img;
	int total_imgs;
} t_canvas;

/* ============================
	(mlx.c)
============================ */

void	init_canvas(t_canvas *canvas, int width, int height);
int	    close_window(t_canvas *canvas);
int	    key_hook(int keycode, t_canvas *canvas);
int     close_window(t_canvas *canvas);
void    init_canvas(t_canvas *canvas, int width, int height);
void    start_mlx(int img_count, t_image *imgs);
void    draw_image_mlx(t_canvas *canvas, t_image *img);

#endif