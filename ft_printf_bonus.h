/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:05:51 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:14:06 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H
# include "libft/libft.h"
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

typedef union s_int_handler
{
	unsigned long			ulong;
	long					slong;
}							t_un_int_handler;

typedef struct s_format
{
	int						plus;
	int						space;
	int						minus;
	int						zero;
	int						width;
	int						precision;
	int						hash;
	char					specifier;
	int						signed_value;
	int						is_negative;
	int						is_upper;
	int						flag;
	int						base;
	char					tmp_buf[64];
	int						tmp_index;
}							t_format;

typedef struct s_const
{
	int						buffer_size;
	char					*flags;
	char					*specifiers;
	char					lower_symbols[16];
	char					upper_symbols[16];
}							t_const;

typedef struct s_data
{
	char					*str;
	int						str_index;
	va_list					ap;
	int						char_written;
	char					*buf;
	int						buf_index;
	t_format				format;
	t_const					constants;
}							t_data;

int							ft_printf(const char *format, ...);
int							init_data(t_data *data, const char *format);
int							parse_format(t_data *data);
char						in(const char *big, char little);
int							my_atoi(char *nptr, int *index);

void						flush_buf(t_data *data);
void						write_buf(t_data *data, char ch);
void						putnchar_in_buf(t_data *data, int n, char ch);
void						putnstr_in_buf(t_data *data, int n, char *str);
void						itoa_base_buf(t_data *data,
								t_un_int_handler int_handler);

void						print_char(t_data *data, char ch);
int							str_padding_spaces(t_data *data, char *str);
void						print_string(t_data *data, char *str);
void						put_sign(t_data *data);
void						set_padding_zeros(t_data *data, int *zeros);
void						set_padding_spaces(t_data *data, int *spaces,
								int zeros);
void						print_int(t_data *data,
								t_un_int_handler int_handler);
void						render_format(t_data *data);

#endif