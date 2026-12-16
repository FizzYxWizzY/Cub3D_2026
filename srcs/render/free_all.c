/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:55:54 by mflury            #+#    #+#             */
/*   Updated: 2024/10/22 03:52:59 by mflury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	free_all(t_file *file)
{
	int	i;

	i = 0;
	if (file->textures.north)
		free(file->textures.north);
	if (file->textures.south)
		free(file->textures.south);
	if (file->textures.east)
		free(file->textures.east);
	if (file->textures.west)
		free(file->textures.west);
	if (file->mappath)
		free(file->mappath);
	if (!file->map)
		return ;
	while (i < (file->maplinecount + 2))
		free(file->map[i++]);
	free(file->map);
}
