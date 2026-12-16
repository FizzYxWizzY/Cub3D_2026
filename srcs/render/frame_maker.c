/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame_maker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:30:00 by mflury            #+#    #+#             */
/*   Updated: 2026/12/10 09:38:04 by ethrober         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	draw_background(t_mlx *mlx, int ceiling, int floor)
{
	int		y;
	size_t	x;

	y = 0;
	x = 0;
	while (y < SCREENHEIGHT)
	{
		while (x < SCREENWIDTH)
		{
			if (y < (SCREENHEIGHT / 2))
				mlx_put_pixel_to_image(mlx, x++, y, ceiling);
			else
				mlx_put_pixel_to_image(mlx, x++, y, floor);
		}
		x = 0;
		++y;
	}
}

int	frame_maker(t_structptr *s)
{
	update_moves(s);
	mlx_destroy_image(s->mlx->mlx, s->mlx->img);
	s->mlx->img = mlx_new_image(s->mlx->mlx, SCREENWIDTH, SCREENHEIGHT);
	s->mlx->addr = mlx_get_data_addr(s->mlx->img,
			&s->mlx->bits_per_pixel, &s->mlx->line_length, &s->mlx->endian);
	draw_background(s->mlx, s->file->textures.trgb_ceiling,
		s->file->textures.trgb_floor);
	s->r->x = 0;
	while (s->r->x < SCREENWIDTH)
	{
		init_casting_loop(s->r);
		dda(s->r, s->file->map);
		calc_dist(s->r);
		if (s->r->side == 0)
			s->r->wallx = s->r->posy + s->r->perpwalldist * s->r->raydiry;
		else
			s->r->wallx = s->r->posx + s->r->perpwalldist * s->r->raydirx;
		s->r->wallx -= floor((s->r->wallx));
		calc_tex(s);
		s->r->x++;
	}
	mlx_clear_window(s->mlx->mlx, s->mlx->mlx_win);
	mlx_put_image_to_window(s->mlx->mlx, s->mlx->mlx_win, s->mlx->img, 0, 0);
	return (0);
}
