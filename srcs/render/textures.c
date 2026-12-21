/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:41:03 by mflury            #+#    #+#             */
/*   Updated: 2026/12/21 17:44:00 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	choose_texture(t_structptr *ctx, int texX, int texY)
{
	if (ctx->ray->side == 1 && ctx->ray->raydiry < 0)
		ctx->ray->color = mlx_get_pixel_from_image(ctx->img[3], texX, texY);
	else if (ctx->ray->side == 1 && ctx->ray->raydiry > 0)
		ctx->ray->color = mlx_get_pixel_from_image(ctx->img[2], texX, texY);
	else if (ctx->ray->side == 0 && ctx->ray->raydirx < 0)
		ctx->ray->color = mlx_get_pixel_from_image(ctx->img[0], texX, texY);
	else if (ctx->ray->side == 0 && ctx->ray->raydirx > 0)
		ctx->ray->color = mlx_get_pixel_from_image(ctx->img[1], texX, texY);
}

void	calc_tex(t_structptr *ctx)
{
	int		texx;
	int		texy;
	double	step;
	double	texpos;
	int		y;

	texx = (int)(ctx->ray->wallx * (double)64);
	if (ctx->ray->side == 0 && ctx->ray->raydirx > 0)
		texx = 64 - texx - 1;
	if (ctx->ray->side == 1 && ctx->ray->raydiry < 0)
		texx = 64 - texx - 1;
	step = 1.0 * 64 / ctx->ray->lineheight;
	texpos = (ctx->ray->drawstart - SCREENHEIGHT / 2
		+ ctx->ray->lineheight / 2) * step;
	y = ctx->ray->drawstart;
	while (y < ctx->ray->drawend)
	{
		texy = (int)texpos & (64 - 1);
		texpos += step;
		choose_texture(ctx, texx, texy);
		mlx_put_pixel_to_image(ctx->mlx, ctx->ray->x, y, ctx->ray->color);
		++y;
	}
}

static void	load_img(t_structptr *ctx, int i, char *path)
{
	t_img	*img;

	img = malloc(sizeof(t_img));
	ctx->img[i] = img;
	img->texture = mlx_xpm_file_to_image(ctx->mlx->mlx, path,
			&img->img_width, &img->img_height);
	img->addr = mlx_get_data_addr(img->texture, &img->bits_per_pixel,
			&img->line_length, &img->endian);
}

void	set_texture_to_image(t_structptr *ctx)
{
	load_img(ctx, 0, ctx->file->textures.north);
	load_img(ctx, 1, ctx->file->textures.south);
	load_img(ctx, 2, ctx->file->textures.east);
	load_img(ctx, 3, ctx->file->textures.west);
}

void	free_texture_image(t_structptr *ctx)
{
	int	i;

	i = 0;
	while (i < 4)
		free(ctx->img[i++]);
}
