/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_listener.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:48:44 by mflury            #+#    #+#             */
/*   Updated: 2026/12/10 09:26:47 by ethrober         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	keeb_listener(int keycode, t_structptr *s)
{
	if (keycode == KEY_ESC)
		cclose(s);
	else if (keycode == KEY_W)
		s->r->keys[0] = 1;
	else if (keycode == KEY_S)
		s->r->keys[1] = 1;
	else if (keycode == KEY_A)
		s->r->keys[2] = 1;
	else if (keycode == KEY_D)
		s->r->keys[3] = 1;
	else if (keycode == KEY_LEFT)
		s->r->keys[4] = 1;
	else if (keycode == KEY_RIGHT)
		s->r->keys[5] = 1;
	return (0);
}

int	keyup_listener(int keycode, t_structptr *s)
{
	if (keycode == KEY_W)
		s->r->keys[0] = 0;
	else if (keycode == KEY_S)
		s->r->keys[1] = 0;
	else if (keycode == KEY_A)
		s->r->keys[2] = 0;
	else if (keycode == KEY_D)
		s->r->keys[3] = 0;
	else if (keycode == KEY_LEFT)
		s->r->keys[4] = 0;
	else if (keycode == KEY_RIGHT)
		s->r->keys[5] = 0;
	return (0);
}
