#include "main.h"

/**
 * prime_helper - checks if n has a divisor starting from d
 * @n: the number
 * @d: the current divisor
 *
 * Return: 1 if n is prime, 0 otherwise
 */
int prime_helper(int n, int d)
{
	if (d > n / d)
		return (1);
	if (n % d == 0)
		return (0);
	return (prime_helper(n, d + 1));
}

/**
 * is_prime_number - checks if a number is prime
 * @n: the number
 *
 * Return: 1 if n is prime, 0 otherwise
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	return (prime_helper(n, 2));
}
