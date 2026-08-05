/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_mdata.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbofengo <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 14:18:18 by jbofengo          #+#    #+#             */
/*   Updated: 2026/08/05 14:41:28 by jbofengo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "ft_malloc.h"

void	insert_free_node( t_free_mdata *new_node, t_free_mdata **tree )
{
	t_free_mdata	*grandfather = (*tree)->prev;
	t_free_mdata	*father = *tree;
	t_free_mdata	*son = new_node;
	t_free_mdata	*uncle;
	size_t		father_size;

	if (!father)
	{
		father = son;
		father->size |= BLACK_NODE;
		return ;
	}
	father_size = father->size & CLEAN_SIZE_FLAGS;
	if (son->size <= father_size)
	{
		if (!father->left)
		{
			father->left = son;
			son->father = father;
			son->left = NULL;
			son->right = NULL;

			if (grandfather->left == father)
				uncle = grandfather->right;
			else
				uncle = grandfather->left;

			if (father->size & RED_NODE)
			{
				if (uncle && (uncle->size & RED_NODE))
				{
					uncle->size |= BLACK_NODE;
					father->size |= BLACK_NODE;
					grandfather->size &= CLEAN_SIZE_FLAGS;
				}
				else
				{
					//ROTATION
				}
			}
		}
		else
			return (insert_free_node( son, &father->left ));
		
	}
	else
	{
		if (!father->right && (father->size & RED_NODE))
		{
		
		}
		else
			return (insert_free_node( son, &father->right ));
	}
}
