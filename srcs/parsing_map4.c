/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map4.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 12:32:31 by paboute           #+#    #+#             */
/*   Updated: 2025/02/10 12:34:31 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	ft_check_coll_surround(t_recup *recup, int i, int j)
{
    if (recup->map[i-1][j] == '1' && recup->map[i+1][j] == '1' &&
        recup->map[i][j-1] == '1' && recup->map[i][j+1] == '1')
    {
        return (1);
    }
    return (0);
}

int	ft_check_coll(t_recup *recup)
{
    int	i;
    int	j;

    i = 0;
    while (i < recup->nblines)
    {
        j = 0;
        while (recup->map[i][j])
        {
            if (recup->map[i][j] == 'C')
            {
                if (ft_check_coll_surround(recup, i, j) == 1)
                    return (1);
            }
            j++;
        }
        i++;
    }
    return (0);
}
