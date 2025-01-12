/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shift.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 17:08:23 by paboute           #+#    #+#             */
/*   Updated: 2025/01/12 17:09:57 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	shift_up(t_recup *recup, int x, int y)
{
	if (recup->map[x - 1][y] == '0')
		recup->coord_depart.x -= 1;
}

void	shift_down(t_recup *recup, int x, int y)
{
	if (recup->map[x + 1][y] == '0')
	{
		recup->coord_depart.x += 1;
	}
}

void	shift_right(t_recup *recup, int x, int y)
{
	if (recup->map[x][y + 1] == '0')
		recup->coord_depart.y += 1;
}

void	shift_left(t_recup *recup, int x, int y)
{
	if (recup->map[x][y - 1] == '0')
		recup->coord_depart.y -= 1;
}
