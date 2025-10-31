
#include <stdio.h>
#include <malloc.h>
#include <ctype.h>

typedef struct node {
	enum {
		ADD,
		MULTI,
		VAL
	}   type;
	int val;
	struct node *l;
	struct node *r;
}   node;

void	destroy_tree(node *n)
{
	if (!n)
		return ;
	if (n->type != VAL)
	{
		destroy_tree(n->l);
		destroy_tree(n->r);
	}
	free(n);
}

void	unexpected(char c)
{
	if (c)
		printf("Unexpected token '%c'\n", c);
	else
		printf("Unexpected end of file\n");
}

int accept(char** s, char c)
{
	if (**s == c)
	{
		(*s)++;
		return (1);
	}
	return (0);
}

int expect(char** s, char c)
{
	if (accept(s, c))
		return (1);
	return (0);
}

node*	parse_expr(char**);

node*	parse_factor(char** s)
{
	node*	node = NULL;

	if (accept(s, '('))
	{
		node = parse_expr(s);
		if (!expect(s, ')'))
			return (NULL);
	}
	else if (isdigit(**s))
	{
		node = calloc(1, sizeof(node));
		node->val = **s - 48;
		node->l = NULL;
		node->r = NULL;
		node->type = VAL;
		(*s)++;
	}
	return (node);
}

node*	parse_term(char** s)
{
	node*	ret = NULL;
	node*	next = NULL;

	ret = parse_factor(s);
	if (!ret)
		return (NULL);
	while (accept(s, '*'))
	{
		next = ret;
		ret = calloc(1, sizeof(node));
		ret->type = MULTI;
		ret->l = next;
		ret->r = parse_factor(s);
		if (!ret->r)
		{
			destroy_tree(ret);
			return (NULL);
		}
	}
	return (ret);
}

//Goes through all + until different character
//Calls parse_term blindly when encountering a different char:
//	parse_term doesn´t see '*':
//		parse_term calls parse_factor
//	parse_term does see '*':
//		parse_term reads though and calls parse_factor when it encounters a non '*'


node*	parse_expr(char** s)
{
	node*	ret = NULL;
	node*	next;

	ret = parse_term(s);
	while (accept(s, '+'))
	{
		next = ret;
		ret = calloc(1, sizeof(node));
		ret->type = ADD;
		ret->l = next;
		ret->r = parse_term(s);
		if (!ret->r)
		{
			destroy_tree(ret);
			return (NULL);
		}
	}
	return (ret);
}

node*	parse_string(char* s)
{
	node*	ret = parse_expr(&s);

	if (*s || !ret) 
	{
		unexpected(*s);
		destroy_tree(ret);
		return (NULL);
	}
	return (ret);
}

int eval_tree(node* tree)
{
	switch (tree->type)
	{
		case ADD:
			return (eval_tree(tree->l) + eval_tree(tree->r));
		case MULTI:
			return (eval_tree(tree->l) * eval_tree(tree->r));
		case VAL:
			return (tree->val);
	}
}

int main(int argc, char** argv)
{
	if (argc != 2)
		return (1);
	node* tree = parse_string(argv[1]);
	if (!tree)
		return (1);
	printf("%d\n", eval_tree(tree));
	destroy_tree(tree);
}
