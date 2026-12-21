/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:48:44 by mflury            #+#    #+#             */
/*   Updated: 2026/12/21 18:05:19 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	clean_close(t_structptr *ctx)
{
	mlx_clear_window(ctx->mlx->mlx, ctx->mlx->mlx_win);
	mlx_destroy_image(ctx->mlx->mlx, ctx->mlx->img);
	mlx_destroy_image(ctx->mlx->mlx, ctx->img[0]->texture);
	mlx_destroy_image(ctx->mlx->mlx, ctx->img[1]->texture);
	mlx_destroy_image(ctx->mlx->mlx, ctx->img[2]->texture);
	mlx_destroy_image(ctx->mlx->mlx, ctx->img[3]->texture);
	mlx_destroy_window(ctx->mlx->mlx, ctx->mlx->mlx_win);
	mlx_destroy_display(ctx->mlx->mlx);
	free_texture_image(ctx);
	free(ctx->mlx->mlx);
	free_all(ctx->file);
	exit(0);
}

static int	can_move(t_structptr *ctx, double dx, double dy)
{
	double	off[4];
	int		i;
	int		x;
	int		y;

	off[0] = 0.01;
	off[1] = 0.1;
	off[2] = 0;
	off[3] = -0.1;
	i = 0;
	while (i < 4)
	{
		x = (int)(ctx->ray->posx + dx + off[i]);
		y = (int)(ctx->ray->posy + dy + off[i]);
		if (ctx->file->map[x][y] == '1' || ctx->file->map[x][y] == ' ')
			return (0);
		i++;
	}
	return (1);
}

void	move(t_structptr *ctx, double dx, double dy)
{
	if (can_move(ctx, dx, dy))
	{
		ctx->ray->posx += dx;
		ctx->ray->posy += dy;
	}
}

void	rotate(t_structptr *ctx, double alpha)
{
	double	olddirx;
	double	oldplanex;

	olddirx = ctx->ray->dirx;
	ctx->ray->dirx = ctx->ray->dirx * cos(alpha) - ctx->ray->diry * sin(alpha);
	ctx->ray->diry = olddirx * sin(alpha) + ctx->ray->diry * cos(alpha);
	oldplanex = ctx->ray->planex;
	ctx->ray->planex = ctx->ray->planex * cos(alpha) - ctx->ray->planey * sin(alpha);
	ctx->ray->planey = oldplanex * sin(alpha) + ctx->ray->planey * cos(alpha);
}

void	update_moves(t_structptr *ctx)
{
	t_casting	*ray;

	ray = ctx->ray;
	if (ray->keys[0])
		move(ctx, ray->dirx * MOVE_SPEED, ray->diry * MOVE_SPEED);
	if (ray->keys[1])
		move(ctx, -ray->dirx * MOVE_SPEED, -ray->diry * MOVE_SPEED);
	if (ray->keys[2])
		move(ctx, -ray->diry * MOVE_SPEED, ray->dirx * MOVE_SPEED);
	if (ray->keys[3])
		move(ctx, ray->diry * MOVE_SPEED, -ray->dirx * MOVE_SPEED);
	if (ray->keys[4])
		rotate(ctx, ROT_SPEED);
	if (ray->keys[5])
		rotate(ctx, -ROT_SPEED);
}
