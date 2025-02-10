/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actualization.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 17:08:23 by paboute           #+#    #+#             */
/*   Updated: 2025/01/17 17:24:41 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	catch_coll(t_recup *recup)
{
	int	k;

	k = 0;
	while (k < recup->nbr_coll)
	{
		if (recup->coord_coll[k].x == recup->coord_charact.x \
	&& recup->coord_coll[k].y == recup->coord_charact.y)
		{
			recup->coord_coll[k].x = -1;
			recup->coord_coll[k].y = -1;
			recup->coll_catched++;
		}
		k++;
	}
}

void	nbr_moves(t_recup *recup, int x, int y)
{
	if (recup->coord_charact.x != x || recup->coord_charact.y != y)
	{
		recup->nbr_move++;
		printf("%d\n", recup->nbr_move);
	}
}

void	actualization2(t_recup *recup, int x, int y)
{
	if (recup->up != 0)
		shift_up(recup, x, y);
	else if (recup->down != 0)
		shift_down(recup, x, y);
	else if (recup->left != 0)
		shift_left(recup, x, y);
	else if (recup->right != 0)
		shift_right(recup, x, y);
}

void	actualization(t_recup *recup)
{
	int	x;
	int	y;
	int	k;

	x = recup->coord_charact.x;
	y = recup->coord_charact.y;
	k = 0;
	actualization2(recup, x, y);
	nbr_moves(recup, x, y);
	catch_coll(recup);
	ft_draw(recup);
	while (k < recup->nbr_exit)
	{
		if (recup->coord_exit[k].x == recup->coord_charact.x \
	&& recup->coord_exit[k].y == recup->coord_charact.y)
		{
			if (recup->nbr_coll == recup->coll_catched)
			{
				printf("You won with %d moves\n", recup->nbr_move);
				mlx_destroy_window(recup->data.mlx_ptr, recup->data.mlx_win);
			}
		}
		k++;
	}
}
