/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:41:03 by mflury            #+#    #+#             */
/*   Updated: 2026/12/10 09:36:35 by ethrober         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	choose_texture(t_structptr *s, int texX, int texY)
{
	if (s->r->side == 1 && s->r->raydiry < 0)
		s->r->color = mlx_get_pixel_from_image(s->img[3], texX, texY);
	else if (s->r->side == 1 && s->r->raydiry > 0)
		s->r->color = mlx_get_pixel_from_image(s->img[2], texX, texY);
	else if (s->r->side == 0 && s->r->raydirx < 0)
		s->r->color = mlx_get_pixel_from_image(s->img[0], texX, texY);
	else if (s->r->side == 0 && s->r->raydirx > 0)
		s->r->color = mlx_get_pixel_from_image(s->img[1], texX, texY);
}

void	calc_tex(t_structptr *s)
{
	int		texx;
	int		texy;
	double	step;
	double	texpos;
	int		y;

	texx = (int)(s->r->wallx * (double)64);
	if (s->r->side == 0 && s->r->raydirx > 0)
		texx = 64 - texx - 1;
	if (s->r->side == 1 && s->r->raydiry < 0)
		texx = 64 - texx - 1;
	step = 1.0 * 64 / s->r->lineheight;
	texpos = (s->r->drawstart - SCREENHEIGHT / 2 + s->r->lineheight / 2) * step;
	y = s->r->drawstart;
	while (y < s->r->drawend)
	{
		texy = (int)texpos & (64 - 1);
		texpos += step;
		choose_texture(s, texx, texy);
		mlx_put_pixel_to_image(s->mlx, s->r->x, y, s->r->color);
		++y;
	}
}

static void	load_img(t_structptr *s, int i, char *path)
{
	t_img	*img;

	img = malloc(sizeof(t_img));
	s->img[i] = img;
	img->texture = mlx_xpm_file_to_image(s->mlx->mlx, path,
			&img->img_width, &img->img_height);
	img->addr = mlx_get_data_addr(img->texture, &img->bits_per_pixel,
			&img->line_length, &img->endian);
}

void	set_texture_to_image(t_structptr *s)
{
	load_img(s, 0, s->file->textures.north);
	load_img(s, 1, s->file->textures.south);
	load_img(s, 2, s->file->textures.east);
	load_img(s, 3, s->file->textures.west);
}

void	free_texture_image(t_structptr *s)
{
	int	i;

	i = 0;
	while (i < 4)
		free(s->img[i++]);
}
