/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   myMLX.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:47:04 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 13:12:58 by tarini           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MYMLX_H
#define MYMLX_H

# define WIN_W 800
# define WIN_H 600
# define ESC 65307
# define SPACE 32

typedef struct
{
	void *mlx;
	void *win;
	void *img;
	char *addr;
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

#endif MYMLX_H