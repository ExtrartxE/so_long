/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/11 17:21:31 by paboute           #+#    #+#             */
/*   Updated: 2025/02/11 17:21:32 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

// Vérifie si une case est valide et accessible
int is_valid(t_recup *recup, int x, int y, int **visited)
{
	if (x < 0 || y < 0 || x >= recup->nblines || y >= recup->line_len)
		return (0);
	if ((recup->map[x][y] == '0' || recup->map[x][y] == 'C') && !visited[x][y])
		return (1);
	return (0);
}

void init_movements(int *dx, int *dy)
{
	dx[0] = -1;
	dx[1] = 1;
	dx[2] = 0;
	dx[3] = 0;
	dy[0] = 0;
	dy[1] = 0;
	dy[2] = -1;
	dy[3] = 1;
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
	enqueue(queue, &rear, recup->coord_charact.x, recup->coord_charact.y); // Utilise recup->coord_charact
	visited[recup->coord_charact.x][recup->coord_charact.y] = 1;
	while (front < rear)
	{
		current = queue[front++];
		process_neighbors(recup, queue, &rear, current, visited, dx, dy);
	}
}

// Vérifie si tous les collectibles et la sortie sont accessibles
int check_collectibles_exit(t_recup *recup, int **visited)
{
	int i;
	int j;

	// Vérifier les collectibles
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

	// Vérifier la sortie
	i = 0;
	while (i < recup->nbr_exit)
	{
		if (!visited[recup->coord_exit[i].x][recup->coord_exit[i].y])
			return (0);
		i++;
	}

	return (1);
}

// Alloue et initialise la matrice visited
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

// Vérifie si un chemin valide existe
int is_path_valid(t_recup *recup)
{
	int **visited;
	int valid;

	visited = init_visited(recup);
	if (!visited)
		return (0);
	bfs(recup, visited); // Appel simplifié de bfs
	valid = check_collectibles_exit(recup, visited);
	free_visited(visited, recup);
	return (valid);
}

// Libère la matrice visited
void free_visited(int **visited, t_recup *recup)
{
	int i;

	i = 0;
	while (i < recup->nblines)
		free(visited[i++]);
	free(visited);
}

// Vérifie et affiche une erreur si le chemin est invalide
void check_valid_path(t_recup *recup)
{
	if (!is_path_valid(recup))
		ft_error(recup, "Error\nInvalid path: collectibles or exit are unreachable\n");
}
