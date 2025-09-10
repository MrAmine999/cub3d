/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shapes.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:53:24 by monabati          #+#    #+#             */
/*   Updated: 2025/09/03 20:59:01 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SHAPES_H
#define SHAPES_H

/*
this struct is used by draw_line(t_data *data, t_line line, int color),
ofc because of norminette!

 - x_start   : X-coordinate of the line's start point
 - y_start   : Y-coordinate of the line's start point
 - x_finish  : X-coordinate of the line's end point
 - y_finish  : Y-coordinate of the line's end point

the other variable is used in function (norminette ofc!).
*/
typedef struct s_line
{
	double		x_start;
	double		y_start;
	double		x_finish;
	double		y_finish;
	float	distance_x;
	float	distance_y;
}	t_line;

/*
this struct is used by draw_circle(t_data *data, t_circle circle, int color),
ofc because of norminette!

 - x		: X-coordinate of the circle's center on the screen
 - y		: Y-coordinate of the circle's center on the screen
 - radius	: Radius (length) of the circle
*/
typedef struct s_circle
{
	int	x;
	int	y;
	int	radius;
}	t_circle;

/*
this struct is used by draw_rectangle(t_data *data, t_rectangle rectangle, int color),
ofc because of norminette!

 - x : X-coordinate of the top-left corner (in pixels)
 - y : Y-coordinate of the top-left corner (in pixels)
 - h : Height of the rectangle (in pixels)
 - w : Width of the rectangle (in pixels)
*/
typedef struct s_rectangle
{
	int	x;
	int	y;
	int	h;
	int	w;
}	t_rectangle;

/*
this struct is used by draw_square(t_data *data, t_square square, int color),
ofc because of norminette!

 - x	: X-coordinate of the top-left corner (in pixels)
 - y	: Y-coordinate of the top-left corner (in pixels)
 - size	: Length of one side of the square (in pixels)
*/
typedef struct s_square
{
	int	x;
	int	y;
	int	size;
}	t_square;

#endif