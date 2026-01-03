/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_run.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 22:34:11 by smaitre           #+#    #+#             */
/*   Updated: 2025/05/30 00:04:23 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "module_exec.h"
#include "module_parser.h"
#include "module_assembly.h"
#include "module_expand.h"

bool	run_exec(t_ast_node *first, int lv)
{
	int	code;

	if (lv < 7)
		return (false);
	if (first == NULL)
		return (false);
	code = exec_node(first);
	set_code(code);
	return (true);
}

int	exec_node(t_ast_node *node)
{
	if (!node)
		return (EXIT_SUCCESS);
	if (node->type == AST_SUBSHELL)
		return (exec_subshell(node));
	if (node->tclass == ACL_OPERAND)
		return (exec_command(node));
	if (node->type == AST_PIPE)
		return (exec_pipeline(node));
	if (node->type == AST_AND || node->type == AST_OR)
		return (exec_and_or(node));
	if (node->type == AST_SEQ)
		return (exec_sequence(node));
	return (EXIT_FAILURE);
}
