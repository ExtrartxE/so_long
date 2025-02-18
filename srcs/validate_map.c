/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 16:19:48 by paboute           #+#    #+#             */
/*   Updated: 2025/02/18 16:48:00 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	explore_map(t_recup *recup, int x, int y, int **visited)
{
	if (x < 0 || y < 0 || x >= recup->nblines || y >= recup->sizeline)
		return ;
	if (visited[x][y] || recup->map[x][y] == '1')
		return ;
	visited[x][y] = 1;
	explore_map(recup, x - 1, y, visited);
	explore_map(recup, x + 1, y, visited);
	explore_map(recup, x, y - 1, visited);
	explore_map(recup, x, y + 1, visited);
}

static int	ft_malloc_visited(int ***visited, int nblines, int sizeline)
{
	int	i;

	*visited = malloc(sizeof(int *) * nblines);
	if (!*visited)
		return (0);
	i = 0;
	while (i < nblines)
	{
		(*visited)[i] = malloc(sizeof(int) * sizeline);
		if (!(*visited)[i])
			return (0);
		i++;
	}
	return (1);
}

static void	ft_free_visited(int **visited, int nblines)
{
	int	i;

	i = 0;
	while (i < nblines)
	{
		free(visited[i]);
		i++;
	}
	free(visited);
}

static int	ft_check_accessibility(t_recup *recup, int **visited)
{
	int	i;

	i = 0;
	while (i < recup->nbr_coll)
	{
		if (!visited[recup->coord_coll[i].x][recup->coord_coll[i].y])
			return (0);
		i++;
	}
	i = 0;
	while (i < recup->nbr_exit)
	{
		if (!visited[recup->coord_exit[i].x][recup->coord_exit[i].y])
			return (0);
		i++;
	}
	return (1);
}

int	ft_is_possible(t_recup *recup)
{
	int	**visited;
	int	i;
	int	j;

	if (!ft_malloc_visited(&visited, recup->nblines, recup->sizeline))
		return (0);
	i = 0;
	while (i < recup->nblines)
	{
		j = 0;
		while (j < recup->sizeline)
		{
			visited[i][j] = 0;
			j++;
		}
		i++;
	}
	explore_map(recup, recup->coord_charact.x, recup->coord_charact.y, visited);
	i = ft_check_accessibility(recup, visited);
	ft_free_visited(visited, recup->nblines);
	return (i);
}
