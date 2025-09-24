/**
 * @file F2_1.c
 * @author Andrea Jans
 * @brief Floating Point Arithmetic with Integers
 * @version 1.0
 * @date 2024-09-23
 */
#define OVERFLOW_VALUE 2147483648LL
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

/**
 * @brief Get the absolute value of an integer
 */
int abs_int(int x)
{
    return x < 0 ? -x : x;
}

/**
 * @brief Find the greatest common divisor
 */
int gcd(int a, int b)
{
    a = abs_int(a);
    b = abs_int(b);
    while (b != 0)
    {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

/**
 * @brief Count number of digits in an integer
 */
int get_digits(int num)
{
    int digits = 0;
    // Base Case: If the number is 0, it has 1 digit
    if (num == 0)
        digits = 1;
    else { // General Case
        num = abs_int(num);
        while (num != 0)
        {
            digits++;
            num /= 10;
        }
    }
    return digits;
}

/**
 * @brief Add sign to the string if number is negative
 * @param num The integer to check
 * @param str The char array to store result
 * @param pos Position in the array
 * @param len Length available
 * @return New position in the array, or -1 if error
 */
int write_sign(int num, char str[], int pos, int len)
{
    // Check for room
    if (pos >= len - 1)
        return -1;

    if (num < 0)
    {
        str[pos++] = '-';
    }
    return pos;
}

/**
 * @brief Write a decimal point to the string
 * @param str The char array to store result
 * @param pos Position in the array
 * @param len Length available
 * @return New position in the array, or -1 if error
 */
int write_decimal(char str[], int pos, int len)
{
    // Check for room
    if (pos >= len - 1)
        return -1;

    str[pos++] = '.';
    return pos;
}

/**
 * @brief Write a single digit to the string
 * @param digit The digit to write (0-9)
 * @param str The char array to store result
 * @param pos Position in the array
 * @param len Length available
 * @return New position in the array, or -1 if error
 */
int write_digit(unsigned char digit, char str[], int pos, int len)
{
    // Check for room
    if (pos >= len - 1)
        return -1;
    // Check for valid digit
    if (digit > 9)
        return -1;

    str[pos] = '0' + digit;
    return pos + 1;
}

/**
 * @brief Convert integer to string and store in char array
 * @param num The integer to convert
 * @param str The char array to store result
 * @param pos Position in the array
 * @param len Length available
 * @return New position after writing, or -1 if error
 */
int write_whole(int num, char str[], int pos, int len)
{
    // Check for room
    if (pos >= len)
        return -1;

    // Special case for zero
    if (num == 0)
    {
        pos = write_digit(0, str, pos, len);
        return pos;
    }

    // Write sign if negative
    pos = write_sign(num, str, pos, len);
    if (pos == -1)
        return -1;

    num = abs_int(num);

    int digits = get_digits(num);
    // Check for room
    if (pos + digits >= len)
        return -1; // No Room for Whole Number

    // Write digits backwards
    int end_pos = pos + digits - 1;
    while (num > 0)
    {
        unsigned char digit = (unsigned char)num % 10;
        write_digit(digit, str, end_pos--, len);
        num /= 10;
    }

    return pos + digits;
}

int write_fractional(int num, int den, char str[], int pos, int len)
{
    // Check for room
    if (pos >= len)
        return -1;
    // Denominator must not be zero
    if (den == 0)
        return -1; // Division by zero

    // No fractional part
    if (num == 0)
        return pos; // No fractional part

    num = abs_int(num);
    den = abs_int(den);

    // Write decimal point
    pos = write_decimal(str, pos, len);
    if (pos == -1)
        return -1;

    // Generate decimal digits
    while (num != 0 && pos < len - 1)
    {
        num *= 10;
        int digit = num / den;
        num = num % den;

        pos = write_digit((unsigned char)digit, str, pos, len);
        if (pos == -1)
            break;
    }
    return pos;
}

/**
 * @brief Multiply two long long integers and check for overflow
 * @param a First integer
 * @param b Second integer
 * @return Product if no overflow, otherwise 2147483648 to indicate overflow
 */
long long multiply_long(long long a, long long b)
{
    if (a == 0 || b == 0)
        return 0;

    if (a > OVERFLOW_VALUE / b || a < -OVERFLOW_VALUE / b)
        return OVERFLOW_VALUE; // Indicate overflow

    return a * b;
}

/**
 * @brief Adds two floating point numbers represented by their characteristic and mantissa.
 */
bool add(int c1, int n1, int d1, int c2, int n2, int d2, char result[], int len);

/**
 * @brief Subtracts two floating point numbers represented by their characteristic and mantissa.
 * Formula: (c1 + n1/d1) - (c2 + n2/d2)
 */
bool subtract(int c1, int n1, int d1, int c2, int n2, int d2, char result[], int len)
{
    // Make sure result array is valid
    if (result == 0 || len <= 1)
    {
        return false;
    }
    // Denominators must not be zero
    if (d1 == 0 || d2 == 0)
    {
        return false;
    }

    // Calculate common denominator
    long long common_den = multiply_long((long long)d1, (long long)d2);
    if (common_den == OVERFLOW_VALUE)
        return false;
    // Calculate adjusted numerators for whole and fractional parts of first number
    long long whole1 = multiply_long((long long)c1, common_den);
    if (whole1 == OVERFLOW_VALUE)
        return false;
    long long fract1 = multiply_long((long long)n1, (long long)d2);
    if (fract1 == OVERFLOW_VALUE)
        return false;
    whole1 += fract1;
    // Calculate adjusted numerators for whole and fractional parts of second number
    long long whole2 = multiply_long((long long)c2, common_den);
    if (whole2 == OVERFLOW_VALUE)
        return false;
    long long fract2 = multiply_long((long long)n2, (long long)d1);
    if (fract2 == OVERFLOW_VALUE)
        return false;
    whole2 += fract2;
    
    // Calculate result numerator and denominator
    int result_num = (int)(whole1 - whole2);
    int result_den = (int)common_den;

    // Handle negative denominator
    if (result_den < 0)
    {
        result_num = -result_num;
        result_den = -result_den;
    }

    // Initialize result position
    int pos = 0;

    int whole = result_num / result_den;
    printf("Whole: %d\n", whole);
    // Write integer part
    pos = write_whole(whole, result, pos, len);
    if (pos == -1)
        return false;

    int frac = abs_int(result_num % result_den);
    pos = write_fractional(frac, result_den, result, pos, len);
    if (pos == -1)
        return false;
    // Null terminate
    result[pos] = '\0';

    return true;
}
