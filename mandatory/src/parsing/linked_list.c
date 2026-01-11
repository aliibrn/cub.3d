/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linked_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abbouram <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/13 14:58:47 by abbouram          #+#    #+#             */
/*   Updated: 2024/09/13 15:01:01 by abbouram         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_list	*ft_lstnew(char *first, char *second)
{
	t_list	*newnode;

	newnode = malloc(sizeof(t_list));
	if (!newnode)
		return (NULL);
	newnode->first = ft_strdup(first);
	newnode->second = ft_strdup(second);
	newnode->next = NULL;
	newnode->prev = NULL;
	return (newnode);
}

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next != NULL)
	{
		lst = lst->next;
	}
	return (lst);
}

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (!new)
		return ;
	new->next = *lst;
	if (*lst)
		(*lst)->prev = new;
	*lst = new;
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*add;

	add = ft_lstlast(*lst);
	add->next = new;
	new->prev = add;
	new->next = NULL;
}

void	creat_nodes(t_list **head, char *first, char *second)
{
	t_list	*new;

	if (*head == NULL)
	{
		*head = ft_lstnew(first, second);
	}
	else
	{
		new = malloc(sizeof(t_list));
		new->first = ft_strdup(first);
		new->second = ft_strdup(second);
		new->prev = NULL;
		new->next = NULL;
		ft_lstadd_back(head, new);
	}
}
