*This project has been created as part of the 42 curriculum by kzin-min.*
#
## Description
The goal of this project is to recreate `printf` from `libc`.

Currently, `ft_printf` only does `cspdiuxX` conversions, and does not support `flags`, `width`, `length` and `precisions`.

#
## Algorithm
`ft_printf` walks through the `f` format string only once while checking individual character for `%`. If it is `%`, `ft_convert` is called to handle conversions.

For both `c` and `s`, the conversions are similar, but for `diupxX`, struct `t_state` and union `t_num` is used together to keep track of the integer's `base` and the current number to convert.

The struct `t_state` holds all the working data, most importantly how many characters written.

The union `t_num` is used as a trick to ease out `signed` to `unsigned` conversions as they occupy the same memory space.

#
## Instructions
Use `make` to compile into `libftprintf.a` file.
<br>
Check out `ft_printf.h` to understand how it is written.

#
## Resources
Main resources are:
1. [Oceano](https://www.youtube.com/channel/UCgq3a4_mJ0YCwzWu4tW90kQ)'s *printf* series.
2. [CodeBrowser](https://codebrowser.dev)

[bro42](https://github.com/wxsonz/bro42.git) was used as the main testing tool.
<br>
AI is used mainly for explanations and finding hidden bugs.