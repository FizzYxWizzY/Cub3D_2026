/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_listener.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:48:44 by mflury            #+#    #+#             */
/*   Updated: 2026/12/21 17:24:28 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	keeb_listener(int keycode, t_structptr *ctx)
{
	if (keycode == KEY_ESC)
		clean_close(ctx);
	else if (keycode == KEY_W)
		ctx->ray->keys[0] = 1;
	else if (keycode == KEY_S)
		ctx->ray->keys[1] = 1;
	else if (keycode == KEY_A)
		ctx->ray->keys[2] = 1;
	else if (keycode == KEY_D)
		ctx->ray->keys[3] = 1;
	else if (keycode == KEY_LEFT)
		ctx->ray->keys[4] = 1;
	else if (keycode == KEY_RIGHT)
		ctx->ray->keys[5] = 1;
	return (0);
}

int	keyup_listener(int keycode, t_structptr *ctx)
{
	if (keycode == KEY_W)
		ctx->ray->keys[0] = 0;
	else if (keycode == KEY_S)
		ctx->ray->keys[1] = 0;
	else if (keycode == KEY_A)
		ctx->ray->keys[2] = 0;
	else if (keycode == KEY_D)
		ctx->ray->keys[3] = 0;
	else if (keycode == KEY_LEFT)
		ctx->ray->keys[4] = 0;
	else if (keycode == KEY_RIGHT)
		ctx->ray->keys[5] = 0;
	return (0);
}
