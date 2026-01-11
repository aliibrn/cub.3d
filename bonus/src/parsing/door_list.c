/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_list.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbouram <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 14:58:40 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 15:00:28 by abbouram         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_door	*ft_doornew(int x, int y)
{
	t_door	*newnode;

	newnode = malloc(sizeof(t_door));
	if (!newnode)
		return (NULL);
	newnode->x = x;
	newnode->y = y;
	newnode->offset = 0.0f;
	newnode->state = 0;
	newnode->next = NULL;
	newnode->prev = NULL;
	return (newnode);
}

t_door	*ft_doorlast(t_door *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
	{
		lst = lst->next;
	}
	return (lst);
}

void	ft_dooradd_front(t_door **lst, t_door *new)
{
	if (!new)
		return ;
	new->next = *lst;
	if (*lst)
		(*lst)->prev = new;
	*lst = new;
}

void	ft_dooradd_back(t_door **lst, t_door *new)
{
	t_door	*add;

	add = ft_doorlast(*lst);
	add->next = new;
	new->prev = add;
	new->next = NULL;
}

void	creat_door(t_door **head, int x, int y)
{
	t_door	*new;

	if (*head == NULL)
	{
		*head = ft_doornew(x, y);
	}
	else
	{
		new = malloc(sizeof(t_door));
		new->x = x;
		new->y = y;
		new->offset = 0.0f;
		new->state = 0;
		new->prev = NULL;
		new->next = NULL;
		ft_dooradd_back(head, new);
	}
}
