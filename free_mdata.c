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

// CHECAR SE REALMENTE DEVE SE DEFINIR NULL EM VEZ DE OUTRO VALOR, COMO O DE UM ANTIGO NÓ

t_free_mdata	*fix_in_line_case( char const curr_is_left, t_free_mdata *curr, t_free_mdata *curr_father  )
{
	curr->parent = curr_father->parent;
	curr->data |= BIT_TO_BLACK;
	if (curr->parent)
	{
		if (curr->parent->left == curr_father)
			curr->parent->left = curr;
		else
			curr->parent->right = curr;
	}
	curr_father->parent = curr;
	curr_father->data &= BIT_TO_RED;
	if (curr_is_left)
	{
		curr_father->left = NULL;
		curr->right = curr_father;
	}
	else
	{
		curr_father->right = NULL;
		curr->left = curr_father;
	}
	return (curr->parent);
}

t_free_mdata	*fix_zig_zag_case( char const curr_is_left, t_free_mdata *curr_son, t_free_mdata *curr, t_free_mdata *curr_father )
{
	curr_son->parent = curr_father;
	curr->parent = curr_son;
	if (curr_is_left)
	{
		curr_father->left = curr_son;
		curr_son->left = curr;
		curr->right = NULL;
	}
	else
	{
		curr_father->right = curr_son;
		curr_son->right = curr;
		curr->left = NULL;
	}
	return (fix_in_line_case( curr_is_left, curr_son, curr_father ));
}

int	set_brother_addr( t_free_mdata *father, t_free_mdata **brother, t_free_mdata *curr )
{
	*brother = NULL;
	if (father)
		return (0);

	if (curr == father->left)
	{
		*brother = father->right;
		return (1);
	}
	*brother = father->left;
	return (0);
}

void	insert_free_chunk( t_free_mdata *new_node, t_free_mdata **rbt )
{
	t_free_mdata	*curr;
	t_free_mdata	*curr_father;
	t_free_mdata	*curr_brother = NULL;
	t_free_mdata	**curr_son = *rbt;
	size_t		curr_size;
	size_t		new_node_size;
	char		curr_is_left = 0;
	char		curr_son_is_left = 0;
	
	if (!*rbt)
	{
		*rbt = new_node;
		(*rbt)->data |= BIT_TO_BLACK;
		return ;
	}
	new_node_size = new_node->data & SIZE_BITS_ONLY;
	while (*curr_son)
	{
		curr = *curr_son;
		curr_size = curr->data & SIZE_BITS_ONLY;
		curr_father = curr->prev;
		curr_is_left = set_brother_addr( curr_father, &curr_brother, curr );
		if ((curr_son_is_left = new_node_size <= curr_size))
			curr_son = &(*curr)->left;
		else
			curr_son = &(*curr)->right;
	}
	new_node->parent = curr;
	new_node->left = NULL;
	new_node->right = NULL;
	new_node->data |= RED_NODE;
	*curr_son = new_node;
	while (curr_father || *curr_son == new_node)
	{
		if (curr->data & RED_NODE)
		{
			if (curr_brother && (curr_brother->data & RED_NODE)) //RECOLORATION CASE
			{
				curr->data |= BIT_TO_BLACK;
				curr_brother->data |= BIT_TO_BLACK;
				curr_father->data &= BIT_TO_RED;
				curr = curr_father;
			}
			else if (curr_is_left == curr_son_is_left) // ROTATION CASE
				curr = fix_in_line_case( curr_is_left, curr, curr_father );
			else //ZIG ZAG CASE
				curr = fix_zig_zag_case( curr_is_left, curr_son, curr, curr_father );
		}
		curr_father = curr->parent;
		curr_is_left = set_brother_addr( curr_father, &curr_brother, curr );
		*curr_son
	}
	curr->data |= BIT_TO_BLACK;
	//NO FIM ACTUALIZAR **rbt COM O O ULTIMO curr OU SEJA O NOVO TOPO
}
