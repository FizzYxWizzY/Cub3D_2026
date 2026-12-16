/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/02 06:21:02 by mflury            #+#    #+#             */
/*   Updated: 2026/12/10 08:52:04 by ethrober         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	main(int argc, char **argv)
{
	t_file		file;
	t_mlx		mlx;
	t_casting	r;
	t_structptr	s;

	s.file = &file;
	s.mlx = &mlx;
	s.r = &r;
	parse_file(argc, argv, &file);
	set_trgb_all(&file);
	init_mlx(&mlx);
	set_texture_to_image(&s);
	init_casting_base(&r, &file, &s);
	frame_maker(&s);
	mlx_loop_hook(mlx.mlx, frame_maker, &s);
	mlx_hook(mlx.mlx_win, ON_KEYDOWN, (1L << 0), keeb_listener, &s);
	mlx_hook(mlx.mlx_win, ON_KEYUP, (1L << 1), keyup_listener, &s);
	mlx_hook(mlx.mlx_win, ON_DESTROY, 0, cclose, &s);
	mlx_loop(mlx.mlx);
	return (0);
}
