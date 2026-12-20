/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_int_numbers_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odaoud <odaoud@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:20:00 by odaoud            #+#    #+#             */
/*   Updated: 2026/12/02 21:37:36 by odaoud           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	put_sign(t_data *data)
{
	if (data->format.specifier == 'p')
		putnstr_in_buf(data, 2, "0x");
	else if (in("xX", data->format.specifier) && data->format.hash
		&& data->format.tmp_buf[0] != '0')
	{
		if (data->format.is_upper)
			putnstr_in_buf(data, 2, "0X");
		else
			putnstr_in_buf(data, 2, "0x");
	}
	else if (data->format.signed_value)
	{
		if (data->format.is_negative)
			putnchar_in_buf(data, 1, '-');
		else if (data->format.plus)
			putnchar_in_buf(data, 1, '+');
		else if (data->format.space)
			putnchar_in_buf(data, 1, ' ');
	}
}

void	set_padding_zeros(t_data *data, int *zeros)
{
	int	prefix;

	*zeros = 0;
	if (data->format.precision >= 0)
	{
		if (data->format.precision > data->format.tmp_index)
			*zeros = data->format.precision - data->format.tmp_index;
	}
	else if (data->format.zero && !data->format.minus)
	{
		prefix = 0;
		if (data->format.width > data->format.tmp_index)
			*zeros = data->format.width - data->format.tmp_index;
		if (data->format.specifier == 'p')
			prefix = 2;
		else if (in("xX", data->format.specifier) && data->format.hash
			&& data->format.tmp_buf[0] != '0')
			prefix = 2;
		else if (data->format.signed_value && (data->format.is_negative
				|| data->format.plus || data->format.space))
			prefix = 1;
		*zeros = data->format.width - data->format.tmp_index - prefix;
	}
	if (*zeros < 0)
		*zeros = 0;
}

void	set_padding_spaces(t_data *data, int *spaces, int zeros)
{
	int	prefix;

	prefix = 0;
	if (data->format.specifier == 'p')
		prefix = 2;
	else if (in("xX", data->format.specifier) && data->format.hash
		&& data->format.tmp_buf[0] != '0')
		prefix = 2;
	else if (data->format.signed_value && (data->format.is_negative
			|| data->format.plus || data->format.space))
		prefix = 1;
	*spaces = data->format.width - data->format.tmp_index - zeros - prefix;
	if (*spaces < 0)
		*spaces = 0;
}

int	spical_case(t_data *data, t_un_int_handler int_handler)
{
	if (data->format.specifier == 'p' && int_handler.slong == 0)
	{
		putnstr_in_buf(data, 5, "(nil)");
		return (1);
	}
	return (0);
}

void	print_int(t_data *data, t_un_int_handler int_handler)
{
	int	zeros;
	int	spaces;

	itoa_base_buf(data, int_handler);
	if (spical_case(data, int_handler))
		return ;
	set_padding_zeros(data, &zeros);
	set_padding_spaces(data, &spaces, zeros);
	if (data->format.minus)
	{
		put_sign(data);
		putnchar_in_buf(data, zeros, '0');
		putnstr_in_buf(data, data->format.tmp_index, data->format.tmp_buf);
		putnchar_in_buf(data, spaces, ' ');
	}
	else
	{
		putnchar_in_buf(data, spaces, ' ');
		put_sign(data);
		putnchar_in_buf(data, zeros, '0');
		putnstr_in_buf(data, data->format.tmp_index, data->format.tmp_buf);
	}
}
