/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   myMLX.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tarini <tarini@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:47:04 by tarini            #+#    #+#             */
/*   Updated: 2025/10/26 15:37:51 by tarini           ###   ########.fr       */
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

typedef struct s_canvas {
    void *mlx;
    void *win;
    void **mlx_imgs;
    char **addrs;
    int bits_per_pixel;
    int line_length;
    int endian;
    int current_image;     
    int total_images;      
    t_image *imgs;         
} t_canvas;

/* ============================
	(mlx.c)
============================ */

int	    close_window(t_canvas *canvas);
int	    key_hook(int keycode, t_canvas *canvas);
int     close_window(t_canvas *canvas);
void    init_canvas(t_canvas *canvas, void *mlx, void *win, t_image *imgs, int total_images);
void    start_mlx(int img_count, t_image imgs[MAX_IMAGES]);
void    draw_image_mlx(t_canvas *canvas, int index);

#endif