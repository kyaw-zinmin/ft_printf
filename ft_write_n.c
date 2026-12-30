/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_write_n.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 15:33:10 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/30 17:21:16 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

//	all will operate on unsigned.
//	only check negative for d and i.
//	u, p, x, X must skip the "-" conversion.
static void	ft_write_n(t_state *state, t_num num, char *charset)
{
	t_num	whole;
	t_num	frac;

	whole.sign = 0;
	frac.sign = 0;
	if (ft_chrstr(*state->f, "di") && num.sign < 0)
	{
		num.sign = -num.sign;
		state->count += write(1, "-", 1);
		ft_write_n(state, num, charset);
	}
	else if (num.unsign < state->base)
		state->count += write(1, &charset[num.unsign], 1);
	else
	{
		whole.unsign = num.unsign / state->base;
		ft_write_n(state, whole, charset);
		frac.unsign = num.unsign % state->base;
		ft_write_n(state, frac, charset);
	}
}

void	ft_write_b10(t_state *state)
{
	t_num	num;

	num.sign = 0;
	if (ft_chrstr(*state->f, "di"))
		num.sign = (long)va_arg(state->arg, int);
	else
		num.unsign = (unsigned long)va_arg(state->arg, unsigned int);
	ft_write_n(state, num, LOW_HEX);
}

//	x_is_upper is already parsed.
//	if the void pointer is NULL, print "(nil)".
void	ft_write_b16(t_state *state)
{
	t_num	num;

	num.unsign = 0;
	if (ft_chrstr(*state->f, "xX"))
		num.unsign = (unsigned long)va_arg(state->arg, unsigned int);
	else
	{
		num.unsign = (unsigned long)va_arg(state->arg, void *);
		if (!num.unsign)
		{
			state->count += write(1, "(nil)", 5);
			return ;
		}
		state->count += write(1, "0x", 2);
	}
	if (state->x_is_upper)
		ft_write_n(state, num, UP_HEX);
	else
		ft_write_n(state, num, LOW_HEX);
}
