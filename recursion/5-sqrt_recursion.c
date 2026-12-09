#include "main.h"

/**
 * sqrt_helper - searches the natural square root of n
 * @n: the number
 * @guess: the current number to try
 *
 * Return: the natural square root, or -1 if there is none
 */
int sqrt_helper(int n, int guess)
{
	if (guess > n / guess)
		return (-1);
	if (guess * guess == n)
		return (guess);
	return (sqrt_helper(n, guess + 1));
}

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: the number
 *
 * Return: the natural square root, or -1 if there is none
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);
	if (n == 0)
		return (0);
	return (sqrt_helper(n, 1));
}
