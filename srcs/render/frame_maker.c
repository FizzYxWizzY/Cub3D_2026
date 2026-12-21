/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame_maker.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:30:00 by mflury            #+#    #+#             */
/*   Updated: 2026/12/21 17:38:07 by miflury          ###   ########.fr       */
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

int	frame_maker(t_structptr *ctx)
{
	update_moves(ctx);
	mlx_destroy_image(ctx->mlx->mlx, ctx->mlx->img);
	ctx->mlx->img = mlx_new_image(ctx->mlx->mlx, SCREENWIDTH, SCREENHEIGHT);
	ctx->mlx->addr = mlx_get_data_addr(ctx->mlx->img,
			&ctx->mlx->bits_per_pixel, &ctx->mlx->line_length, &ctx->mlx->endian);
	draw_background(ctx->mlx, ctx->file->textures.trgb_ceiling,
		ctx->file->textures.trgb_floor);
	ctx->ray->x = 0;
	while (ctx->ray->x < SCREENWIDTH)
	{
		init_casting_loop(ctx->ray);
		dda(ctx->ray, ctx->file->map);
		calc_dist(ctx->ray);
		if (ctx->ray->side == 0)
			ctx->ray->wallx = ctx->ray->posy + ctx->ray->perpwalldist * ctx->ray->raydiry;
		else
			ctx->ray->wallx = ctx->ray->posx + ctx->ray->perpwalldist * ctx->ray->raydirx;
		ctx->ray->wallx -= floor((ctx->ray->wallx));
		calc_tex(ctx);
		ctx->ray->x++;
	}
	mlx_clear_window(ctx->mlx->mlx, ctx->mlx->mlx_win);
	mlx_put_image_to_window(ctx->mlx->mlx, ctx->mlx->mlx_win, ctx->mlx->img, 0, 0);
	return (0);
}
