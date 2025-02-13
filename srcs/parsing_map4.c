/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 19:07:45 by paboute           #+#    #+#             */
/*   Updated: 2025/02/13 19:10:52 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	back_track(char **map, int y, int x)
{
	map[y][x] = '2';
	if (map[y + 1][x] != '1' && map[y + 1][x] != '2')
		back_track(map, y + 1, x);
	if (map[y - 1][x] != '1' && map[y - 1][x] != '2')
		back_track(map, y - 1, x);
	if (map[y][x + 1] != '1' && map[y][x + 1] != '2')
		back_track(map, y, x + 1);
	if (map[y][x - 1] != '1' && map[y][x - 1] != '2')
		back_track(map, y, x - 1);
}

int	check_collectibles(char **map, int nblines, int line_len)
{
	int	i;
	int	j;

	i = 0;
	while (i < nblines)
	{
		j = 0;
		while (j < line_len)
		{
			if (map[i][j] == 'C')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	check_exit(char **map, int exit_x, int exit_y)
{
	if (map[exit_x][exit_y] != '2')
		return (0);
	return (1);
}
