/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shift.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 17:08:23 by paboute           #+#    #+#             */
/*   Updated: 2025/01/17 17:24:41 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	shift_up(t_recup *recup, int x, int y)
{
	if (recup->map[x - 1][y] == '0')
		recup->coord_charact.x -= 1;
}

void	shift_down(t_recup *recup, int x, int y)
{
	if (recup->map[x + 1][y] == '0')
	{
		recup->coord_charact.x += 1;
	}
}

void	shift_right(t_recup *recup, int x, int y)
{
	if (recup->map[x][y + 1] == '0')
		recup->coord_charact.y += 1;
}

void	shift_left(t_recup *recup, int x, int y)
{
	if (recup->map[x][y - 1] == '0')
		recup->coord_charact.y -= 1;
}
