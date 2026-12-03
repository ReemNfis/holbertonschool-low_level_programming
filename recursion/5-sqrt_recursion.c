#include "main.h"

/**
 * sqrt_helper - finds the natural square root by trying guesses
 * @n: the number
 * @i: the current guess
 *
 * Return: the square root, or -1 if none
 */
int sqrt_helper(int n, int i)
{
	if (i * i == n)
		return (i);
	if (i * i > n)
		return (-1);
	return (sqrt_helper(n, i + 1));
}

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: the number
 *
 * Return: the square root, or -1 if none
 */
int _sqrt_recursion(int n)
{
	return (sqrt_helper(n, 0));
}
