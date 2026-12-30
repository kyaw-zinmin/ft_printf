/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 14:47:05 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/30 17:19:28 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdbool.h>
# include <unistd.h>

# define SPECIFIER "cspdiuxX%"
# define UP_HEX "0123456789ABCDEF"
# define LOW_HEX "0123456789abcdef"

typedef union u_num
{
	long long			sign;
	unsigned long long	unsign;
}						t_num;

typedef struct s_state
{
	va_list				arg;
	const char			*f;
	unsigned int		base;
	bool				x_is_upper;
	int					count;
}						t_state;

int						ft_printf(const char *f, ...);
int						ft_strlen(char *s);
int						ft_chrstr(char c, char *s);
void					ft_convert(t_state *state);
void					ft_write_b10(t_state *state);
void					ft_write_b16(t_state *state);

#endif