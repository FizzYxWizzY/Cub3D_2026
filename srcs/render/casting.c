/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   casting.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:32:03 by mflury            #+#    #+#             */
/*   Updated: 2026/12/21 17:31:09 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	init_casting_base(t_casting *ray, t_file *file, t_structptr *ctx)
{
	ray->posx = 0.5 + get_start_y(file->map, file);
	ray->posy = 0.5 + get_start_x(file->map, file);
	ray->dirx = -1;
	ray->diry = 0;
	ray->planex = 0;
	ray->planey = 0.666;
	ft_bzero(ray->keys, sizeof(ray->keys));
	pov_side(file->map[(int)ray->posx][(int)ray->posy], ctx);
}

void	init_casting_loop_part_one(t_casting *ray)
{
	ray->camerax = 2 * ray->x / (double)SCREENWIDTH - 1;
	ray->raydirx = ray->dirx + ray->planex * ray->camerax;
	ray->raydiry = ray->diry + ray->planey * ray->camerax;
	ray->mapx = (int)ray->posx;
	ray->mapy = (int)ray->posy;
	if (ray->raydirx == 0)
		ray->deltadistx = 1e30;
	else
		ray->deltadistx = fabs(1 / ray->raydirx);
	if (ray->raydiry == 0)
		ray->deltadisty = 1e30;
	else
		ray->deltadisty = fabs(1 / ray->raydiry);
}

void	init_casting_loop(t_casting *ray)
{
	init_casting_loop_part_one(ray);
	ray->hit = 0;
	if (ray->raydirx < 0)
	{
		ray->stepx = -1;
		ray->sidedistx = (ray->posx - ray->mapx) * ray->deltadistx;
	}
	else
	{
		ray->stepx = 1;
		ray->sidedistx = (ray->mapx + 1.0 - ray->posx) * ray->deltadistx;
	}
	if (ray->raydiry < 0)
	{
		ray->stepy = -1;
		ray->sidedisty = (ray->posy - ray->mapy) * ray->deltadisty;
	}
	else
	{
		ray->stepy = 1;
		ray->sidedisty = (ray->mapy + 1.0 - ray->posy) * ray->deltadisty;
	}
}

void	dda(t_casting *ray, char **worldMap)
{
	while (ray->hit == 0)
	{
		if (ray->sidedistx < ray->sidedisty)
		{
			ray->sidedistx += ray->deltadistx;
			ray->mapx += ray->stepx;
			ray->side = 0;
		}
		else
		{
			ray->sidedisty += ray->deltadisty;
			ray->mapy += ray->stepy;
			ray->side = 1;
		}
		if (worldMap[ray->mapx][ray->mapy] == '1')
			ray->hit = 1;
	}
}

void	calc_dist(t_casting *ray)
{
	if (ray->side == 0)
		ray->perpwalldist = (ray->sidedistx - ray->deltadistx);
	else
		ray->perpwalldist = (ray->sidedisty - ray->deltadisty);
	ray->lineheight = (int)(SCREENHEIGHT / ray->perpwalldist);
	ray->drawstart = -ray->lineheight / 2 + SCREENHEIGHT / 2;
	if (ray->drawstart < 0)
		ray->drawstart = 0;
	ray->drawend = ray->lineheight / 2 + SCREENHEIGHT / 2;
	if (ray->drawend >= SCREENHEIGHT)
		ray->drawend = SCREENHEIGHT;
}
