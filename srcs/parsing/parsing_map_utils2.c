/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map_utils2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oskar <oskar@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 19:17:50 by oskar             #+#    #+#             */
/*   Updated: 2024/10/23 19:17:53 by oskar            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	get_start_y(char **map, t_file *file)
{
	size_t	x;
	int		y;

	x = 0;
	y = 0;
	while (y < (file->maplinecount + 2))
	{
		while (x < (file->maxlength + 2))
		{
			if (map[y][x] == 'N' || map[y][x] == 'S'
				|| map[y][x] == 'E' || map[y][x] == 'W')
				return (y);
			++x;
		}
		++y;
		x = 0;
	}
	return (0);
}

void	free_copy(char **map, t_file *file)
{
	int	i;

	i = 0;
	while (i < (file->maplinecount + 2))
		free(map[i++]);
	free(map);
}

void	print_map_copy(char **map, t_file *file)
{
	int		y;
	size_t	x;

	y = 0;
	x = 0;
	while (y < (file->maplinecount + 2))
	{
		printf("floodfill: '");
		while (x < file->maxlength + 2)
			printf("%c", map[y][x++]);
		printf("'\n");
		x = 0;
		++y;
	}
}

void	is_closed_map(t_file *file)
{
	char	**map;
	size_t	x;
	int		y;

	map = copy_map(file);
	x = get_start_x(map, file);
	y = get_start_y(map, file);
	if ((int)x == 0 || y == 0)
	{
		free_copy(map, file);
		free_all(file);
		error("cant find start player x/y for floodfill.");
	}
	(void)floodfill(map, file, x, y);
	(void)fillflood(map, file, 0, 0);
	free_copy(map, file);
}
