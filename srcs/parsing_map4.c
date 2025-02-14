/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/14 15:22:05 by paboute           #+#    #+#             */
/*   Updated: 2025/02/14 15:28:33 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"


void    ft_flood_fill(char **map, int y, int x)
{
    if (map[y][x] == '1' || map[y][x] == 'F')
        return;
    
    map[y][x] = 'F'; // Marquer la case comme visitée
    
    ft_flood_fill(map, y + 1, x);
    ft_flood_fill(map, y - 1, x);
    ft_flood_fill(map, y, x + 1);
    ft_flood_fill(map, y, x - 1);
}

int ft_check_validity(t_recup *recup, char **map_copy)
{
    int i, j;
    for (i = 0; i < recup->nblines; i++)
    {
        for (j = 0; j < recup->sizeline; j++)
        {
            if (recup->map[i][j] == 'C' || recup->map[i][j] == 'E')
            {
                if (map_copy[i][j] != 'F')
                    return (0);
            }
        }
    }
    return (1);
}

int ft_valid_path(t_recup *recup)
{
    char    **map_copy;
    int     i;

    map_copy = malloc(sizeof(char *) * recup->nblines);
    if (!map_copy)
        return (0);
    for (i = 0; i < recup->nblines; i++)
    {
        map_copy[i] = strdup(recup->map[i]);
        if (!map_copy[i])
        {
            while (--i >= 0)
                free(map_copy[i]);
            free(map_copy);
            return (0);
        }
    }
    
    ft_flood_fill(map_copy, recup->coord_charact.y, recup->coord_charact.x);
    int valid = ft_check_validity(recup, map_copy);
    
    for (i = 0; i < recup->nblines; i++)
        free(map_copy[i]);
    free(map_copy);
    
    return valid;
}
