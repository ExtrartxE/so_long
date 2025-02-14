/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/14 15:22:05 by paboute           #+#    #+#             */
/*   Updated: 2025/02/14 15:26:55 by paboute          ###   ########.fr       */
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

int ft_valid_path(t_recup *recup)
{
    char    **map_copy;
    int     i, j;

    // Allocation et copie de la map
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
    
    // Lancer le backtracking depuis la position du joueur
    ft_flood_fill(map_copy, recup->coord_charact.y, recup->coord_charact.x);
    
    // Vérifier si tous les collectibles et la sortie sont accessibles
    for (i = 0; i < recup->nblines; i++)
    {
        for (j = 0; j < recup->sizeline; j++)
        {
            if (recup->map[i][j] == 'C' || recup->map[i][j] == 'E')
            {
                if (map_copy[i][j] != 'F')
                {
                    for (int k = 0; k < recup->nblines; k++)
                        free(map_copy[k]);
                    free(map_copy);
                    return (0);
                }
            }
        }
    }
    
    // Libérer la copie de la map
    for (i = 0; i < recup->nblines; i++)
        free(map_copy[i]);
    free(map_copy);
    
    return (1);
}

