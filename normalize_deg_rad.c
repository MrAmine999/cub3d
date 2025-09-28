/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normalize_deg_rad.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: monabati <monabati@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 10:16:10 by monabati          #+#    #+#             */
/*   Updated: 2025/08/27 10:17:24 by monabati         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double normalize_deg(double angle)
{
    angle = fmod(angle, 360.0);
    if (angle < 0)
        angle += 360.0;
    return angle;
}

double normalize_rad(double angle)
{
    angle = fmod(angle, 2.0 * M_PI);
    if (angle < 0)
        angle += 2.0 * M_PI;
    return angle;
}
