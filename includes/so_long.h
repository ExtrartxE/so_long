/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 17:08:23 by paboute           #+#    #+#             */
/*   Updated: 2025/02/13 19:09:10 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <mlx.h>
# include <mlx_int.h>

# define BUFFER_SIZE 4096

typedef struct s_coord
{
	int	x;
	int	y;
}		t_coord;

typedef struct s_data
{
	void	*mlx_ptr;
	void	*mlx_win;
	t_img	*window_img;
	t_img	*floor_img;
	t_img	*wall_img;
	t_img	*character_img;
	t_img	*coll_img;
	t_img	*exit_img;
}		t_data;

typedef struct s_recup
{
	char	depart;
	t_coord	coord_charact;
	char	coll;
	int		nbr_coll;
	t_coord	*coord_coll;
	char	exit;
	int		nbr_exit;
	t_coord	*coord_exit;
	char	wrong_charac;
	int		line_len;
	int		empty_line;
	int		nblines;
	int		sizeline;
	char	**map;
	int		up;
	int		down;
	int		right;
	int		left;
	int		coll_catched;
	int		nbr_move;
	t_data	data;
}		t_recup;

//actualization.c
void	actualization(t_recup *recup);

//draw.c
int		ft_draw(t_recup *recup);

//errors.c
void	ft_error(t_recup *recup, char *str);
void	ft_parsing_errors(t_recup *recup);
void	ft_parsing_errors2(t_recup *recup);

//events.c
int		key_press(int keycode, t_recup *recup);
int		key_release(int keycode, t_recup *recup);
int		destroy_hook(t_recup *recup);

//free.c
void	ft_free(t_recup *recup);
void	ft_free2(t_recup *recup);

//get_next_line.c
int		get_next_line(int fd, char **line);

//get_next_line_utils.c
char	*ft_strdup(const char *s1);
int		ft_strlen(const char *str);
char	*ft_strchr(const char *s, int c);
char	*ft_substr(const char *s, unsigned int start, size_t len);

//initialization.c
void	ft_initialisation(t_recup *recup);
void	ft_mlx_init(t_recup *recup);

//mlx_draw.c
void	ft_mlx(t_recup *recup);
int		ft_mlx_rgb_to_int(int r, int g, int b);
void	ft_mlx_draw_pixel(t_img *mlx_img, int x, int y, int color);
int		ft_mlx_get_pixel(t_img *img, int x, int y);

//parsing_map.c
void	ft_map(t_recup *recup, char *str);
void	ft_copy_map(t_recup *recup, char *str);
void	ft_malloc(t_recup *recup);

//parsing_map_2.c
int		ft_surround(t_recup *recup);
int		ft_exit(t_recup *recup, char c, int i, int j);
int		ft_collectible(t_recup *recup, char c, int i, int j);

//parsing_map_3.c
int		ft_first_last_carac(t_recup *recup);
int		ft_rectangular(t_recup *recup);
int		ft_emptyline(t_recup *recup);

//parsing_map4.c
int		check_exit(char **map, int exit_x, int exit_y);
int		check_collectibles(char **map, int nblines, int line_len);
void	back_track(char **map, int y, int x);

//shift.c
void	shift_up(t_recup *recup, int x, int y);
void	shift_down(t_recup *recup, int x, int y);
void	shift_left(t_recup *recup, int x, int y);
void	shift_right(t_recup *recup, int x, int y);

#endif
