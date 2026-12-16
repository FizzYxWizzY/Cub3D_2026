/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map_utils3.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oskar <oskar@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 19:18:05 by oskar             #+#    #+#             */
/*   Updated: 2024/10/23 19:18:07 by oskar            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	copy_lines(t_file *file, char *line)
{
	int		i;
	int		j;

	i = 1;
	j = 0;
	while (line)
	{
		while (line[j])
		{
			if (line[j] != '\n')
				file->map[i][j + 1] = line[j];
			++j;
		}
		++i;
		j = 0;
		free(line);
		line = get_next_line(file->fd);
	}
	free(line);
}

void	fill_map(t_file *file)
{
	char	*line;

	line = NULL;
	while (!is_map_start(line))
	{
		free(line);
		line = get_next_line(file->fd);
	}
	copy_lines(file, line);
}
