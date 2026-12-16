/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   casting.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:32:03 by mflury            #+#    #+#             */
/*   Updated: 2026/12/10 08:53:52 by ethrober         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	init_casting_base(t_casting *casting, t_file *file, t_structptr *s)
{
	casting->posx = 0.5 + get_start_y(file->map, file);
	casting->posy = 0.5 + get_start_x(file->map, file);
	casting->dirx = -1;
	casting->diry = 0;
	casting->planex = 0;
	casting->planey = 0.666;
	ft_bzero(casting->keys, sizeof(casting->keys));
	pov_side(file->map[(int)casting->posx][(int)casting->posy], s);
}

void	init_casting_loop_part_one(t_casting *casting)
{
	casting->camerax = 2 * casting->x / (double)SCREENWIDTH - 1;
	casting->raydirx = casting->dirx + casting->planex * casting->camerax;
	casting->raydiry = casting->diry + casting->planey * casting->camerax;
	casting->mapx = (int)casting->posx;
	casting->mapy = (int)casting->posy;
	if (casting->raydirx == 0)
		casting->deltadistx = 1e30;
	else
		casting->deltadistx = fabs(1 / casting->raydirx);
	if (casting->raydiry == 0)
		casting->deltadisty = 1e30;
	else
		casting->deltadisty = fabs(1 / casting->raydiry);
}

void	init_casting_loop(t_casting *c)
{
	init_casting_loop_part_one(c);
	c->hit = 0;
	if (c->raydirx < 0)
	{
		c->stepx = -1;
		c->sidedistx = (c->posx - c->mapx) * c->deltadistx;
	}
	else
	{
		c->stepx = 1;
		c->sidedistx = (c->mapx + 1.0 - c->posx) * c->deltadistx;
	}
	if (c->raydiry < 0)
	{
		c->stepy = -1;
		c->sidedisty = (c->posy - c->mapy) * c->deltadisty;
	}
	else
	{
		c->stepy = 1;
		c->sidedisty = (c->mapy + 1.0 - c->posy) * c->deltadisty;
	}
}

void	dda(t_casting *r, char **worldMap)
{
	while (r->hit == 0)
	{
		if (r->sidedistx < r->sidedisty)
		{
			r->sidedistx += r->deltadistx;
			r->mapx += r->stepx;
			r->side = 0;
		}
		else
		{
			r->sidedisty += r->deltadisty;
			r->mapy += r->stepy;
			r->side = 1;
		}
		if (worldMap[r->mapx][r->mapy] == '1')
			r->hit = 1;
	}
}

void	calc_dist(t_casting *r)
{
	if (r->side == 0)
		r->perpwalldist = (r->sidedistx - r->deltadistx);
	else
		r->perpwalldist = (r->sidedisty - r->deltadisty);
	r->lineheight = (int)(SCREENHEIGHT / r->perpwalldist);
	r->drawstart = -r->lineheight / 2 + SCREENHEIGHT / 2;
	if (r->drawstart < 0)
		r->drawstart = 0;
	r->drawend = r->lineheight / 2 + SCREENHEIGHT / 2;
	if (r->drawend >= SCREENHEIGHT)
		r->drawend = SCREENHEIGHT;
}
