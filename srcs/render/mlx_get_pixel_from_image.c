/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_get_pixel_from_image.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:37:16 by mflury            #+#    #+#             */
/*   Updated: 2024/10/22 02:37:46 by mflury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	mlx_get_pixel_from_image(t_img *img, int x, int y)
{
	char	*src;

	if (!img || !img->addr)
	{
		ft_putstr_fd("Image is NULL\n", 2);
		return (-1);
	}
	if (x < 0 || y >= img->img_width || y < 0 || y >= img->img_height)
	{
		ft_putstr_fd("Coordinates are out of bounds\n", 2);
		return (-1);
	}
	src = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	return (*(unsigned int *)src);
}
