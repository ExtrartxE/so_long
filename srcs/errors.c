/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 17:08:23 by paboute           #+#    #+#             */
/*   Updated: 2025/02/10 12:31:39 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	ft_parsing_errors(t_recup *recup)
{
	if (recup->empty_line == 1)
		ft_error(recup, "Error\nEmpty line in the map\n");
	if (recup->line_len == -1)
		ft_error(recup, "Error\nMap isn't rectangular");
}

void	ft_parsing_errors2(t_recup *recup)
{
	if (recup->depart == 'x')
		ft_error(recup, "Error\nNo player in the map\n");
	if (recup->depart == 'B')
		ft_error(recup, "Error\nToo many players in the map\n");
	if (recup->wrong_charac == 'B')
		ft_error(recup, "Error\nBad character in the map\n");
	if (recup->coll == 'x')
		ft_error(recup, "Error\nNo collectible in the map\n");
	if (recup->exit == 'x')
		ft_error(recup, "Error\nNo exit in the map\n");
	if (recup->line_len == -1)
		ft_error(recup, "Error\nMap isn't rectangular\n");
	if (ft_rectangular(recup) == 1)
		ft_error(recup, "Error\nMap isn't rectangular\n");
	if (ft_surround(recup) == 1)
		ft_error(recup, "Error\nProblem with surround\n");
	if (ft_first_last_carac(recup) == 1)
		ft_error(recup, "Error\nProblem with surround\n");
	if (ft_check_collectibles(recup) == 1)
        ft_error(recup, "Error\nCollectible surrounded by walls\n");
}

void	ft_error(t_recup *recup, char *str)
{
	write(1, str, ft_strlen(str));
	ft_free(recup);
	exit(0);
}
