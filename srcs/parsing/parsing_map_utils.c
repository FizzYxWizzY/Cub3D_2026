/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oskar <oskar@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 19:17:39 by oskar             #+#    #+#             */
/*   Updated: 2024/10/23 19:17:58 by oskar            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	is_valid_char_only(t_file *file)
{
	int		i;
	size_t	j;

	i = 0;
	j = 0;
	while (i < (file->maplinecount + 2))
	{
		while (j < (file->maxlength + 2))
		{
			if (file->map[i][j] != ' ' && file->map[i][j] != '0'
				&& file->map[i][j] != '1' && file->map[i][j] != 'N'
				&& file->map[i][j] != 'S' && file->map[i][j] != 'E'
				&& file->map[i][j] != 'W' && file->map[i][j] != '\0')
				return (0);
			j++;
		}
		i++;
		j = 0;
	}
	return (1);
}

char	**copy_map(t_file *file)
{
	int		i;
	size_t	j;
	char	**copy;

	i = 0;
	j = 0;
	copy = malloc(sizeof(char *) * (file->maplinecount + 2));
	while (i < (file->maplinecount + 2))
	{
		copy[i] = malloc(sizeof(char) * (file->maxlength + 2));
		while (j < (file->maxlength + 2))
		{
			copy[i][j] = file->map[i][j];
			j++;
		}
		i++;
		j = 0;
	}
	return (copy);
}

int	fillflood(char **map, t_file *file, size_t x, int y)
{
	if (map[y][x] == '1' || map[y][x] == '0')
	{
		if (map[y][x] == '0')
		{
			free_copy(map, file);
			free_all(file);
			error("outter map is fucked up");
			return (1);
		}
		return (0);
	}
	map[y][x] = '1';
	if (x + 1 < file->maxlength + 2)
		fillflood(map, file, x + 1, y);
	if (y + 1 < file->maplinecount + 2)
		fillflood(map, file, x, y + 1);
	if ((int)x - 1 >= 0)
		fillflood(map, file, x - 1, y);
	if (y - 1 >= 0)
		fillflood(map, file, x, y - 1);
	return (0);
}

int	floodfill(char **map, t_file *file, size_t x, int y)
{
	if (map[y][x] == '1' || map[y][x] == ' ')
	{
		if (map[y][x] == ' ')
		{
			free_copy(map, file);
			free_all(file);
			error("inner map is fucked up");
		}
		return (0);
	}
	map[y][x] = '1';
	floodfill(map, file, x + 1, y);
	floodfill(map, file, x, y + 1);
	floodfill(map, file, x - 1, y);
	floodfill(map, file, x, y - 1);
	return (0);
}

size_t	get_start_x(char **map, t_file *file)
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
				return (x);
			++x;
		}
		++y;
		x = 0;
	}
	return (0);
}
