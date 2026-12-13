# Beautiful colorful terminal

Magic of (manual) programming, from Tsoding live stream.

Compile and run with:

```bash
cc -Wall -Werror -o main main.c -lm && ./main
```

## Text

Use `man ascii` to see all ASCII characters.

An ESC `\033` character is to expect how to display the text.

Set the format, for example, `[31;1;4m` is for red and underline, then reset the state with `[0m`.
In this example, the `31` is a predefined color, but it can be replaced with RGB values, such as (255,0,0) for red.

## Triangle

To find out the color of a point inside the triangle, Barycentric coordinates:

$$
u_1 + u_2 + u_3 = 1 \\
p_1 \times u_1 + p_2 \times u_2 + p_3 \times u_3 = p
$$

With $p = (x_p, y_p)$, 3 equations, 3 variables $u_1$, $u_2$ and $u_3$. The color of that point P is

$$
c = c_1 \times u_1 + c_2 \times u_2 + c_3 \times u_3
$$

Simplify to 2 equations 2 variables then use Linear Algebra to solve

$$
u_3 = 1 - u_1 - u_2 \\
p_1 \times u_1 + p_2 \times u_2 + p_3 \times (1 - u_1 - u_2) = p \\
(p_1 - p_3) \times u_1 + (p_2 - p_3) \times u_2 = p - p_3
$$

$$
A = \begin{bmatrix}
x_1 - x_3 && x_2 - x_3 \\
y_1 - y_3 && y_2 - y_3
\end{bmatrix}, \quad
u = \begin{bmatrix}
u_1 \\
u_2
\end{bmatrix}, \quad
B = \begin{bmatrix}
x - x_3 \\
y - y_3
\end{bmatrix} \\
$$

$$
u = A^{-1} \times B \\
\det{A} = (x_1 - x_3) \times (y_2 - y_3) - (y_1 - y_3) \times (x_2 - x_3) \\
A^{-1} = \frac{1}{\det{A}} \begin{bmatrix}
y_2 - y_3 && -(x_2 - x_3) \\
-(y_1 - y_3) && x_1 - x_3
\end{bmatrix}
$$

$$
u_1 = \left[(y_2 - y_3) \times (x - x_3) - (x_2 - x_3) \times (y - y_3)\right] / \det{A} \\
u_2 = \left[-(y_1 - y_3) \times (x - x_3) + (x_1 - x_3) \times (y - y_3)\right] / \det{A} \\
u_3 = 1 - u_1 - u_2
$$

## References

- [Terminal is All You Need](https://youtu.be/hKXsGZGeOic)
- [Dead Internet](https://stackoverflow.com/questions/4842424/list-of-ansi-color-escape-sequences)
- [Barycentric coordinate system](https://en.wikipedia.org/wiki/Barycentric_coordinate_system)
