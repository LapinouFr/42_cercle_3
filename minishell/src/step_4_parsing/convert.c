/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 02:23:12 by smaitre           #+#    #+#             */
/*   Updated: 2025/05/30 00:05:42 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "module_parser.h"

size_t	get_precedence(t_ast_type type)
{
	if (type == AST_PIPE)
		return (3);
	else if (type == AST_OR || type == AST_AND)
		return (2);
	else if (type == AST_SEQ)
		return (1);
	else
		return (0);
}

t_ast_type	get_ast_type(t_tk_type type)
{
	if (type == TOK_PIPE)
		return (AST_PIPE);
	else if (type == TOK_AND_IF)
		return (AST_AND);
	else if (type == TOK_OR_IF)
		return (AST_OR);
	else if (type == TOK_SEMI)
		return (AST_SEQ);
	else if (type == TOK_NEWLINE)
		return (AST_SEQ);
	else if (type == TOK_LPAREN)
		return (AST_SUBSH_MARK);
	else if (type == TOK_RPAREN)
		return (AST_SUBSH_END);
	else
		return (AST_UNKNOWN);
}

t_ast_class	get_ast_class(t_tk_type type)
{
	if (type == TOK_PIPE)
		return (ACL_OPERATOR);
	else if (type == TOK_AND_IF)
		return (ACL_OPERATOR);
	else if (type == TOK_OR_IF)
		return (ACL_OPERATOR);
	else if (type == TOK_SEMI)
		return (ACL_CONTROL);
	else if (type == TOK_NEWLINE)
		return (ACL_CONTROL);
	else if (type == TOK_LPAREN)
		return (ACL_OPERATOR);
	else if (type == TOK_RPAREN)
		return (ACL_OPERAND);
	else if (type == TOK_WORD)
		return (ACL_OPERAND);
	else
		return (ACL_OPERAND);
}
