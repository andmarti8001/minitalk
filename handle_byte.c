#include "minitalk.h"
#include "libft/libft.h"

static	int	ft_utf8_len(int c)
{
	if ((c & 0x80) == 0x00)
		return (1);
	if ((c & 0xE0) == 0xC0)
		return (2);
	if ((c & 0xF0) == 0xE0)
		return (3);
	if ((c & 0xF8) == 0xF0)
		return (4);
	return (1);
}

static	void	w_reset(void *buf, int char_len, int *reset_one, int *reset_two)
{
	*reset_one = 0;
	*reset_two = 0;
	write(1, (char *)buf, char_len);
}

void	ft_handle_byte(unsigned char byte)
{
	static unsigned char	buf[4];
	static int				buf_index = 0;
	static int				char_len = 0;

	if (buf_index == 0)
	{
		char_len = ft_utf8_len(byte);
		buf[buf_index++] = byte;
		if (char_len == 1)
			w_reset((void *)&buf, char_len, &buf_index, &char_len);
	}
	else if ((byte & 0xC0) == 0x80 && buf_index < char_len)
	{
		buf[buf_index++] = byte;
		if (buf_index == char_len)
			w_reset((void *)&buf, char_len, &buf_index, &char_len);
	}
	else
		w_reset((void *)"?", 1, &buf_index, &char_len);
}
