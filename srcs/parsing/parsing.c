/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oskar <oskar@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 19:19:02 by oskar             #+#    #+#             */
/*   Updated: 2024/10/23 19:19:04 by oskar            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	parse_file(int argc, char **argv, t_file *file)
{
	init_data(file);
	check_args(argc, argv, file);
	set_textures(file);
	verify_paths(file);
	set_map(file);
}
