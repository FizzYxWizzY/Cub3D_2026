/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:48:44 by mflury            #+#    #+#             */
/*   Updated: 2026/12/10 09:36:52 by ethrober         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	cclose(t_structptr *s)
{
	mlx_clear_window(s->mlx->mlx, s->mlx->mlx_win);
	mlx_destroy_image(s->mlx->mlx, s->mlx->img);
	mlx_destroy_image(s->mlx->mlx, s->img[0]->texture);
	mlx_destroy_image(s->mlx->mlx, s->img[1]->texture);
	mlx_destroy_image(s->mlx->mlx, s->img[2]->texture);
	mlx_destroy_image(s->mlx->mlx, s->img[3]->texture);
	mlx_destroy_window(s->mlx->mlx, s->mlx->mlx_win);
	mlx_destroy_display(s->mlx->mlx);
	free_texture_image(s);
	free(s->mlx->mlx);
	free_all(s->file);
	exit(0);
}

static int	can_move(t_structptr *s, double dx, double dy)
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
		x = (int)(s->r->posx + dx + off[i]);
		y = (int)(s->r->posy + dy + off[i]);
		if (s->file->map[x][y] == '1' || s->file->map[x][y] == ' ')
			return (0);
		i++;
	}
	return (1);
}

void	move(t_structptr *s, double dx, double dy)
{
	if (can_move(s, dx, dy))
	{
		s->r->posx += dx;
		s->r->posy += dy;
	}
}

void	rotate(t_structptr *s, double alpha)
{
	double	olddirx;
	double	oldplanex;

	olddirx = s->r->dirx;
	s->r->dirx = s->r->dirx * cos(alpha) - s->r->diry * sin(alpha);
	s->r->diry = olddirx * sin(alpha) + s->r->diry * cos(alpha);
	oldplanex = s->r->planex;
	s->r->planex = s->r->planex * cos(alpha) - s->r->planey * sin(alpha);
	s->r->planey = oldplanex * sin(alpha) + s->r->planey * cos(alpha);
}

void	update_moves(t_structptr *s)
{
	t_casting	*r;

	r = s->r;
	if (r->keys[0])
		move(s, r->dirx * MOVE_SPEED, r->diry * MOVE_SPEED);
	if (r->keys[1])
		move(s, -r->dirx * MOVE_SPEED, -r->diry * MOVE_SPEED);
	if (r->keys[2])
		move(s, -r->diry * MOVE_SPEED, r->dirx * MOVE_SPEED);
	if (r->keys[3])
		move(s, r->diry * MOVE_SPEED, -r->dirx * MOVE_SPEED);
	if (r->keys[4])
		rotate(s, ROT_SPEED);
	if (r->keys[5])
		rotate(s, -ROT_SPEED);
}
