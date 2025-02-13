/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_draw.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 17:08:23 by paboute           #+#    #+#             */
/*   Updated: 2025/02/13 19:10:41 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	ft_mlx_get_pixel(t_img *img, int x, int y)
{
	return (*(int *)(img->data + (x * img->bpp / 8 + y * img->size_line)));
}

void	ft_mlx_draw_pixel(t_img *img, int x, int y, int color)
{
	char	*target;

	target = img->data + (x * img->bpp / 8 + y * img->size_line);
	*(int *)target = color;
}

int	ft_mlx_rgb_to_int(int r, int g, int b)
{
	return (r << 16 | g << 8 | b);
}

int	check_win(t_recup *recup)
{
	if (!recup->data.mlx_win)
		return (1);
	return (0);
}

void	ft_mlx(t_recup *recup)
{
	back_track(recup->map, recup->coord_charact.x, recup->coord_charact.y);
	ft_parsing_errors2(recup);
	ft_mlx_init(recup);
	ft_draw(recup);
	mlx_loop_hook(recup->data.mlx_ptr, check_win, recup);
	mlx_hook(recup->data.mlx_win, ClientMessage, \
	StructureNotifyMask, destroy_hook, recup);
	mlx_hook(recup->data.mlx_win, KeyPress, KeyPressMask, key_press, recup);
	mlx_hook(recup->data.mlx_win, KeyRelease, \
	KeyReleaseMask, key_release, recup);
	mlx_hook(recup->data.mlx_win, Expose, ExposureMask, ft_draw, recup);
	mlx_loop(recup->data.mlx_ptr);
	ft_free(recup);
}
