/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec2.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenchkr <obenchkr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/16 08:22:46 by obenchkr          #+#    #+#             */
/*   Updated: 2024/09/09 06:03:09 by obenchkr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

typedef struct s_vec2f
{
	float	x;
	float	y;
}			t_vec2f;

typedef struct s_vec2
{
	int		x;
	int		y;
}			t_vec2;

t_vec2f		vec2_rotate(t_vec2f v, float angle);
t_vec2f		vec2_normalize(t_vec2f v);
t_vec2f		new_vec2(float x, float y);
