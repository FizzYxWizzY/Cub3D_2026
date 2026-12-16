/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_textures_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oskar <oskar@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 19:18:24 by oskar             #+#    #+#             */
/*   Updated: 2024/10/23 19:18:26 by oskar            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

// im paid by the character, xoxo <3

// why would i think if it works fine without thinking?

void	verify_paths(t_file *file)
{
	if (open(file->textures.north, O_RDONLY) == -1)
	{
		free_all(file);
		error("north texture not found.");
	}
	if (open(file->textures.south, O_RDONLY) == -1)
	{
		free_all(file);
		error("south texture not found.");
	}
	if (open(file->textures.east, O_RDONLY) == -1)
	{
		free_all(file);
		error("east texture not found.");
	}
	if (open(file->textures.west, O_RDONLY) == -1)
	{
		free_all(file);
		error("west texture not found.");
	}
}

int	set_colors(int *tab, char *line)
{
	int		i;
	char	**codes;
	char	*start;

	i = 0;
	while (line[i] == 'F' || line[i] == 'C'
		|| line[i] == ' ' || line[i] == '\t')
		i++;
	start = &line[i];
	codes = ft_split(start, ',');
	i = 0;
	while (codes[i])
	{
		if (ft_atoi(codes[i]) < 0 || ft_atoi(codes[i]) > 255)
		{
			while (codes[i])
				free(codes[i++]);
			free(codes);
			return (0);
		}
		tab[i] = ft_atoi(codes[i]);
		free(codes[i++]);
	}
	free(codes);
	return (1);
}

char	*set_path(char *line)
{
	int		i;
	int		j;
	int		k;
	char	*path;

	i = 0;
	j = 0;
	k = 0;
	while (line[i] == 'N' || line[i] == 'O' || line[i] == 'S'
		|| line[i] == 'W' || line[i] == 'E' || line[i] == 'A'
		|| line[i] == ' ' || line[i] == '\t')
		i++;
	while (line[i + j])
		j++;
	path = malloc(sizeof(char) * (j + 1));
	while (line[i] && line[i] != '\n' && line[i] != ' ' && line[i] != '\t')
		path[k++] = line[i++];
	path[k] = '\0';
	return (path);
}

void	set_tex_fc(char *line, t_file *file, int *tab)
{
	if (!set_colors(tab, line))
	{
		free(line);
		free_all(file);
		error("RGB out of range. [0-255]");
	}
}

void	line_check(char *line, t_file *file)
{
	int	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (line[i] == 'N')
		file->textures.north = set_path(line);
	else if (line[i] == 'S')
		file->textures.south = set_path(line);
	else if (line[i] == 'W')
		file->textures.west = set_path(line);
	else if (line[i] == 'E')
		file->textures.east = set_path(line);
	else if (line[i] == 'F')
		set_tex_fc(line, file, file->textures.floor);
	else if (line[i] == 'C')
		set_tex_fc(line, file, file->textures.ceiling);
	else
		return ;
	file->textures.count++;
}
