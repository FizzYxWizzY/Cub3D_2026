/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_textures_utils2.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oskar <oskar@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 19:18:39 by oskar             #+#    #+#             */
/*   Updated: 2024/10/23 19:18:45 by oskar            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

// i wont turn on my brain! i wont turn on my brain! i wont turn on my brain!

int	path_check(char *map_path)
{
	int	i;

	i = 0;
	while (map_path[i])
	{
		if (map_path[i] == '.' && map_path[i + 1] != '\0')
			if (map_path[i + 1] == 'c' && map_path[i + 2] != '\0')
				if (map_path[i + 2] == 'u' && map_path[i + 3] != '\0')
					if (map_path[i + 3] == 'b' && map_path[i + 4] == '\0')
						return (0);
		i++;
	}
	return (1);
}
