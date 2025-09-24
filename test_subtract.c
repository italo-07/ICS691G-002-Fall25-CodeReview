/**
 * @file test_subtract.c
 * @author Test Suite
 * @brief Test cases for the subtract function
 * @version 1.0
 * @date 2024-09-23
 */

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Include the subtract function and helpers
// (In a real embedded system, you'd include the header file)
extern bool subtract(int c1, int n1, int d1, int c2, int n2, int d2, char result[], int len);

/**
 * @brief Helper function to compare strings
 */
bool strings_equal(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return false;
        }
        i++;
    }
    return str1[i] == str2[i]; // Both should be '\0'
}

/**
 * @brief Print test result
 */
void print_test_result(const char* test_name, bool passed, const char* expected, const char* actual) {
    printf("Test %s: %s\n", test_name, passed ? "PASSED" : "FAILED");
    if (!passed) {
        printf("  Expected: '%s'\n", expected);
        printf("  Actual:   '%s'\n", actual);
    }
    printf("\n");
}

/**
 * @brief Test subtract function with various cases
 */
int main() {
    char result[100];
    bool success;
    int test_count = 0;
    int passed_count = 0;
    
    printf("Testing subtract function...\n\n");
    
    // Test 1: Basic subtraction with positive result
    // (3 + 1/2) - (1 + 1/4) = 3.5 - 1.25 = 2.25
    test_count++;
    success = subtract(3, 1, 2, 1, 1, 4, result, 100);
    if (success && strings_equal(result, "2.25")) {
        passed_count++;
        print_test_result("Basic positive subtraction", true, "2.25", result);
    } else {
        print_test_result("Basic positive subtraction", false, "2.25", success ? result : "FAILED");
    }
    
    // Test 2: Subtraction resulting in negative number
    // (1 + 1/4) - (3 + 1/2) = 1.25 - 3.5 = -2.25
    test_count++;
    success = subtract(1, 1, 4, 3, 1, 2, result, 100);
    if (success && strings_equal(result, "-2.25")) {
        passed_count++;
        print_test_result("Negative result subtraction", true, "-2.25", result);
    } else {
        print_test_result("Negative result subtraction", false, "-2.25", success ? result : "FAILED");
    }
    
    // Test 3: Subtraction resulting in integer
    // (5 + 1/2) - (2 + 1/2) = 5.5 - 2.5 = 3
    test_count++;
    success = subtract(5, 1, 2, 2, 1, 2, result, 100);
    if (success && strings_equal(result, "3")) {
        passed_count++;
        print_test_result("Integer result subtraction", true, "3", result);
    } else {
        print_test_result("Integer result subtraction", false, "3", success ? result : "FAILED");
    }
    
    // Test 4: Subtraction with zero result
    // (2 + 1/3) - (2 + 1/3) = 0
    test_count++;
    success = subtract(2, 1, 3, 2, 1, 3, result, 100);
    if (success && strings_equal(result, "0")) {
        passed_count++;
        print_test_result("Zero result subtraction", true, "0", result);
    } else {
        print_test_result("Zero result subtraction", false, "0", success ? result : "FAILED");
    }
    
    // Test 5: Subtraction with repeating decimal
    // (1 + 0/1) - (0 + 1/3) = 1 - 0.333... = 0.666...
    test_count++;
    success = subtract(1, 0, 1, 0, 1, 3, result, 100);
    // Should start with "0.666666"
    bool starts_correct = success && result[0] == '0' && result[1] == '.' && 
                         result[2] == '6' && result[3] == '6' && result[4] == '6';
    if (starts_correct) {
        passed_count++;
        print_test_result("Repeating decimal subtraction", true, "0.666...", result);
    } else {
        print_test_result("Repeating decimal subtraction", false, "0.666...", success ? result : "FAILED");
    }
    
    // Test 6: Error case - division by zero in first denominator
    test_count++;
    success = subtract(1, 1, 0, 2, 1, 2, result, 100);
    if (!success) {
        passed_count++;
        print_test_result("Division by zero d1", true, "FAILED (expected)", "FAILED");
    } else {
        print_test_result("Division by zero d1", false, "FAILED (expected)", result);
    }
    
    // Test 7: Error case - division by zero in second denominator
    test_count++;
    success = subtract(1, 1, 2, 2, 1, 0, result, 100);
    if (!success) {
        passed_count++;
        print_test_result("Division by zero d2", true, "FAILED (expected)", "FAILED");
    } else {
        print_test_result("Division by zero d2", false, "FAILED (expected)", result);
    }
    
    // Test 8: Error case - null result array
    test_count++;
    success = subtract(1, 1, 2, 2, 1, 2, 0, 100);
    if (!success) {
        passed_count++;
        print_test_result("Null result array", true, "FAILED (expected)", "FAILED");
    } else {
        print_test_result("Null result array", false, "FAILED (expected)", "PASSED (unexpected)");
    }
    
    // Test 9: Error case - insufficient buffer length
    test_count++;
    success = subtract(1000, 1, 2, 1, 1, 2, result, 3); // Need more than 3 chars for "999.5"
    if (!success) {
        passed_count++;
        print_test_result("Insufficient buffer", true, "FAILED (expected)", "FAILED");
    } else {
        print_test_result("Insufficient buffer", false, "FAILED (expected)", result);
    }
    
    // Test 10: Edge case - large numbers (but within range)
    // (100 + 3/4) - (50 + 1/4) = 100.75 - 50.25 = 50.5
    test_count++;
    success = subtract(100, 3, 4, 50, 1, 4, result, 100);
    if (success && strings_equal(result, "50.5")) {
        passed_count++;
        print_test_result("Large numbers subtraction", true, "50.5", result);
    } else {
        print_test_result("Large numbers subtraction", false, "50.5", success ? result : "FAILED");
    }
    
    // Test 11: Negative characteristics
    // (-2 + 1/2) - (1 + 1/4) = -1.5 - 1.25 = -2.75
    test_count++;
    success = subtract(-2, 1, 2, 1, 1, 4, result, 100);
    if (success && strings_equal(result, "-2.75")) {
        passed_count++;
        print_test_result("Negative characteristic", true, "-2.75", result);
    } else {
        print_test_result("Negative characteristic", false, "-2.75", success ? result : "FAILED");
    }
    
    // Test 12: Mixed positive/negative
    // (-1 + 1/2) - (-2 + 1/4) = -0.5 - (-1.75) = -0.5 + 1.75 = 1.25
    test_count++;
    success = subtract(-1, 1, 2, -2, 1, 4, result, 100);
    if (success && strings_equal(result, "1.25")) {
        passed_count++;
        print_test_result("Mixed signs subtraction", true, "1.25", result);
    } else {
        print_test_result("Mixed signs subtraction", false, "1.25", success ? result : "FAILED");
    }
    
    // Summary
    printf("=== Test Summary ===\n");
    printf("Total tests: %d\n", test_count);
    printf("Passed: %d\n", passed_count);
    printf("Failed: %d\n", test_count - passed_count);
    printf("Success rate: %.1f%%\n", (float)passed_count / test_count * 100);
    
    return (passed_count == test_count) ? 0 : 1;
}