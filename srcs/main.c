/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/02 06:21:02 by mflury            #+#    #+#             */
/*   Updated: 2026/12/21 17:38:26 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	main(int argc, char **argv)
{
	t_file		file;
	t_mlx		mlx;
	t_casting	ray;
	t_structptr	ctx;

	ctx.file = &file;
	ctx.mlx = &mlx;
	ctx.ray = &ray;
	parse_file(argc, argv, &file);
	set_trgb_all(&file);
	init_mlx(&mlx);
	set_texture_to_image(&ctx);
	init_casting_base(&ray, &file, &ctx);
	frame_maker(&ctx);
	mlx_loop_hook(mlx.mlx, frame_maker, &ctx);
	mlx_hook(mlx.mlx_win, ON_KEYDOWN, (1L << 0), keeb_listener, &ctx);
	mlx_hook(mlx.mlx_win, ON_KEYUP, (1L << 1), keyup_listener, &ctx);
	mlx_hook(mlx.mlx_win, ON_DESTROY, 0, clean_close, &ctx);
	mlx_loop(mlx.mlx);
	return (0);
}
