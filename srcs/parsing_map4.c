/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 21:19:32 by paboute           #+#    #+#             */
/*   Updated: 2025/02/11 21:19:37 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdlib.h>

// Structure pour stocker les coordonnées d'une case
typedef struct s_point {
    int x;
    int y;
} t_point;

// Fonction pour vérifier si une case est valide et accessible
int is_valid(t_recup *recup, int x, int y, int visited[recup->nblines][recup->line_len])
{
    if (x < 0 || y < 0 || x >= recup->nblines || y >= recup->line_len)
        return (0);
    if (recup->map[x][y] != '1' && !visited[x][y])
        return (1);
    return (0);
}

// Fonction BFS pour explorer la carte
void bfs(t_recup *recup, int start_x, int start_y, int visited[recup->nblines][recup->line_len])
{
    t_point queue[recup->nblines * recup->line_len];
    int front;
    int rear;
    int dx[4];
    int dy[4];
    int i;

    front = 0;
    rear = 0;
    dx[0] = -1;
    dx[1] = 1;
    dx[2] = 0;
    dx[3] = 0;
    dy[0] = 0;
    dy[1] = 0;
    dy[2] = -1;
    dy[3] = 1;

    queue[rear].x = start_x;
    queue[rear].y = start_y;
    rear++;
    visited[start_x][start_y] = 1;

    while (front < rear)
    {
        t_point current;
        current = queue[front];
        front++;
        i = 0;
        while (i < 4)
        {
            int new_x;
            int new_y;

            new_x = current.x + dx[i];
            new_y = current.y + dy[i];
            if (is_valid(recup, new_x, new_y, visited))
            {
                visited[new_x][new_y] = 1;
                queue[rear].x = new_x;
                queue[rear].y = new_y;
                rear++;
            }
            i++;
        }
    }
}

// Fonction pour vérifier si tous les collectibles sont accessibles
int check_collectibles(t_recup *recup, int visited[recup->nblines][recup->line_len])
{
    int i;
    int j;

    i = 0;
    while (i < recup->nblines)
    {
        j = 0;
        while (j < recup->line_len)
        {
            if (recup->map[i][j] == 'C' && !visited[i][j])
                return (0);
            j++;
        }
        i++;
    }
    return (1);
}

// Fonction pour vérifier si la sortie est accessible
int check_exit(t_recup *recup, int visited[recup->nblines][recup->line_len])
{
    int i;

    i = 0;
    while (i < recup->nbr_exit)
    {
        int exit_x;
        int exit_y;

        exit_x = recup->coord_exit[i].x;
        exit_y = recup->coord_exit[i].y;
        if (!visited[exit_x][exit_y])
            return (0);
        i++;
    }
    return (1);
}

// Fonction principale pour vérifier la validité de la carte
void check_map_validity(t_recup *recup)
{
    int visited[recup->nblines][recup->line_len];
    int i;
    int j;

    i = 0;
    while (i < recup->nblines)
    {
        j = 0;
        while (j < recup->line_len)
        {
            visited[i][j] = 0;
            j++;
        }
        i++;
    }

    bfs(recup, recup->coord_charact.x, recup->coord_charact.y, visited);

    if (!check_collectibles(recup, visited))
        ft_error(recup, "Error\nCollectibles are unreachable\n");

    if (!check_exit(recup, visited))
        ft_error(recup, "Error\nExit is unreachable\n");
}
