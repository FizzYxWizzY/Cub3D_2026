/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pov_side.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mflury <mflury@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:39:37 by mflury            #+#    #+#             */
/*   Updated: 2026/12/10 09:01:33 by ethrober         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	pov_side(char mapcell, t_structptr *s)
{
	if (mapcell == 'N')
		rotate(s, 2 * PI);
	else if (mapcell == 'S')
		rotate(s, PI);
	else if (mapcell == 'W')
		rotate(s, PI / 2);
	else if (mapcell == 'E')
		rotate(s, -PI / 2);
}
