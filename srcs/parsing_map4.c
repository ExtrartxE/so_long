/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 17:21:31 by paboute           #+#    #+#             */
/*   Updated: 2025/02/11 17:42:53 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
** Retourne 1 si la case (x, y) est accessible (c'est-à-dire que ce n'est pas un mur)
** et qu'elle n'a pas déjà été visitée, sinon retourne 0.
*/
int is_valid(t_recup *recup, int x, int y, int **visited)
{
    if (x < 0 || y < 0 || x >= recup->nblines || y >= recup->line_len)
        return (0);
    if (recup->map[x][y] != '1' && !visited[x][y])
        return (1);
    return (0);
}

/*
** Vérifie que la case de départ du personnage n'est pas un mur.
*/
int is_start_valid(t_recup *recup)
{
    if (recup->map[recup->coord_charact.x][recup->coord_charact.y] == '1')
        return (0);
    return (1);
}

void init_movements(int *dx, int *dy)
{
    dx[0] = -1;  // Haut
    dx[1] =  1;  // Bas
    dx[2] =  0;  // Gauche
    dx[3] =  0;  // Droite
    dy[0] =  0;  // Haut
    dy[1] =  0;  // Bas
    dy[2] = -1;  // Gauche
    dy[3] =  1;  // Droite
}

void enqueue(t_coord *queue, int *rear, int x, int y)
{
    queue[*rear].x = x;
    queue[*rear].y = y;
    (*rear)++;
}

void process_neighbors(t_recup *recup, t_coord *queue, int *rear, t_coord current, int **visited, int *dx, int *dy)
{
    int i;
    int new_x;
    int new_y;

    i = 0;
    while (i < 4)
    {
        new_x = current.x + dx[i];
        new_y = current.y + dy[i];
        if (is_valid(recup, new_x, new_y, visited))
        {
            visited[new_x][new_y] = 1;
            enqueue(queue, rear, new_x, new_y);
        }
        i++;
    }
}

void bfs(t_recup *recup, int **visited)
{
    t_coord queue[recup->nblines * recup->line_len];
    int front;
    int rear;
    int dx[4];
    int dy[4];
    t_coord current;

    init_movements(dx, dy);
    front = 0;
    rear = 0;
    /* On démarre le BFS à partir de la position du personnage */
    enqueue(queue, &rear, recup->coord_charact.x, recup->coord_charact.y);
    visited[recup->coord_charact.x][recup->coord_charact.y] = 1;
    while (front < rear)
    {
        current = queue[front++];
        process_neighbors(recup, queue, &rear, current, visited, dx, dy);
    }

    /* Vérification explicite des sorties sans boucle */
    if (recup->nbr_exit > 0)
    {
        if (!visited[recup->coord_exit[0].x][recup->coord_exit[0].y])
        {
            printf("Erreur: la sortie (%d, %d) n'est pas atteignable !\n",
                   recup->coord_exit[0].x, recup->coord_exit[0].y);
            /* On pourrait ici définir un flag d'erreur ou agir en conséquence */
        }
        if (recup->nbr_exit > 1)
        {
            if (!visited[recup->coord_exit[1].x][recup->coord_exit[1].y])
            {
                printf("Erreur: la sortie (%d, %d) n'est pas atteignable !\n",
                       recup->coord_exit[1].x, recup->coord_exit[1].y);
            }
        }
        if (recup->nbr_exit > 2)
        {
            if (!visited[recup->coord_exit[2].x][recup->coord_exit[2].y])
            {
                printf("Erreur: la sortie (%d, %d) n'est pas atteignable !\n",
                       recup->coord_exit[2].x, recup->coord_exit[2].y);
            }
        }
    }
}

/*
** Vérifie que tous les collectibles (indiqués par 'C') et la (les) sortie(s)
** sont accessibles depuis la position du personnage.
*/
int check_collectibles_exit(t_recup *recup, int **visited)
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
    if (recup->nbr_exit > 0)
    {
        if (!visited[recup->coord_exit[0].x][recup->coord_exit[0].y])
            return (0);
    }
    if (recup->nbr_exit > 1)
    {
        if (!visited[recup->coord_exit[1].x][recup->coord_exit[1].y])
            return (0);
    }
    if (recup->nbr_exit > 2)
    {
        if (!visited[recup->coord_exit[2].x][recup->coord_exit[2].y])
            return (0);
    }
    return (1);
}

/*
** Alloue et initialise la matrice "visited" qui a la même taille que la map.
*/
int **init_visited(t_recup *recup)
{
    int **visited;
    int i;
    int j;

    visited = malloc(sizeof(int *) * recup->nblines);
    if (!visited)
        return (NULL);
    i = 0;
    while (i < recup->nblines)
    {
        visited[i] = malloc(sizeof(int) * recup->line_len);
        if (!visited[i])
        {
            while (i >= 0)
                free(visited[i--]);
            free(visited);
            return (NULL);
        }
        j = 0;
        while (j < recup->line_len)
            visited[i][j++] = 0;
        i++;
    }
    return (visited);
}

void free_visited(int **visited, t_recup *recup)
{
    int i = 0;
    while (i < recup->nblines)
        free(visited[i++]);
    free(visited);
}

/*
** Exécute le BFS pour marquer toutes les cases accessibles depuis le personnage,
** puis vérifie que tous les collectibles et la/les sortie(s) sont atteignables.
*/
int is_path_valid(t_recup *recup)
{
    int **visited;
    int valid;

    if (!is_start_valid(recup))
    {
        ft_error(recup, "Error\nStarting position is surrounded by walls or invalid\n");
        return (0);
    }

    visited = init_visited(recup);
    if (!visited)
        return (0);
    bfs(recup, visited);
    valid = check_collectibles_exit(recup, visited);
    free_visited(visited, recup);
    return (valid);
}

void check_valid_path(t_recup *recup)
{
    if (!is_path_valid(recup))
        ft_error(recup, "Error\nInvalid path: collectibles or exit are unreachable\n");
}
