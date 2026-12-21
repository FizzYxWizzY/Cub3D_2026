/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pov_side.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: miflury <miflury@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 02:39:37 by mflury            #+#    #+#             */
/*   Updated: 2026/12/21 18:07:17 by miflury          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	pov_side(char mapcell, t_structptr *ctx)
{
	if (mapcell == 'N')
		rotate(ctx, 2 * PI);
	else if (mapcell == 'S')
		rotate(ctx, PI);
	else if (mapcell == 'W')
		rotate(ctx, PI / 2);
	else if (mapcell == 'E')
		rotate(ctx, -PI / 2);
}
