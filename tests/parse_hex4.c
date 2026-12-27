/*
  Copyright (c) 2009-2017 Dave Gamble and cJSON contributors

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in
  all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
  THE SOFTWARE.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unity/examples/unity_config.h"
#include "unity/src/unity.h"
#include "common.h"

static void assert_parse_hex4(unsigned int expected, const char * const input)
{
    unsigned int result = 0;
    TEST_ASSERT_TRUE_MESSAGE(parse_hex4((const unsigned char*)input, &result), "Failed to parse valid hex4.");
    TEST_ASSERT_EQUAL_UINT_MESSAGE(expected, result, "Parsed hex4 value mismatch.");
}

static void parse_hex4_should_parse_all_combinations(void)
{
    unsigned int number = 0;
    unsigned char digits_lower[6];
    unsigned char digits_upper[6];
    /* test all combinations */
    for (number = 0; number <= 0xFFFF; number++)
    {
        unsigned int result = 0;
        TEST_ASSERT_EQUAL_INT_MESSAGE(4, sprintf((char*)digits_lower, "%.4x", number), "sprintf failed.");
        TEST_ASSERT_EQUAL_INT_MESSAGE(4, sprintf((char*)digits_upper, "%.4X", number), "sprintf failed.");

        TEST_ASSERT_TRUE_MESSAGE(parse_hex4(digits_lower, &result), "Failed to parse lowercase digits.");
        TEST_ASSERT_EQUAL_UINT_MESSAGE(number, result, "Lowercase hex4 mismatch.");
        TEST_ASSERT_TRUE_MESSAGE(parse_hex4(digits_upper, &result), "Failed to parse uppercase digits.");
        TEST_ASSERT_EQUAL_UINT_MESSAGE(number, result, "Uppercase hex4 mismatch.");
    }
}

static void parse_hex4_should_parse_mixed_case(void)
{
    assert_parse_hex4(0xBEEF, "beef");
    assert_parse_hex4(0xBEEF, "beeF");
    assert_parse_hex4(0xBEEF, "beEf");
    assert_parse_hex4(0xBEEF, "beEF");
    assert_parse_hex4(0xBEEF, "bEef");
    assert_parse_hex4(0xBEEF, "bEeF");
    assert_parse_hex4(0xBEEF, "bEEf");
    assert_parse_hex4(0xBEEF, "bEEF");
    assert_parse_hex4(0xBEEF, "Beef");
    assert_parse_hex4(0xBEEF, "BeeF");
    assert_parse_hex4(0xBEEF, "BeEf");
    assert_parse_hex4(0xBEEF, "BeEF");
    assert_parse_hex4(0xBEEF, "BEef");
    assert_parse_hex4(0xBEEF, "BEeF");
    assert_parse_hex4(0xBEEF, "BEEf");
    assert_parse_hex4(0xBEEF, "BEEF");
}

static void parse_hex4_should_reject_invalid_digits(void)
{
    unsigned int result = 0x1234;
    TEST_ASSERT_FALSE(parse_hex4((const unsigned char*)"ZZZZ", &result));
    TEST_ASSERT_FALSE(parse_hex4((const unsigned char*)"00G0", &result));
    TEST_ASSERT_FALSE(parse_hex4((const unsigned char*)"123/", &result));
    TEST_ASSERT_FALSE(parse_hex4((const unsigned char*)"123:", &result));
    TEST_ASSERT_FALSE(parse_hex4((const unsigned char*)"123@", &result));
    TEST_ASSERT_FALSE(parse_hex4((const unsigned char*)"123G", &result));
    TEST_ASSERT_FALSE(parse_hex4((const unsigned char*)"123`", &result));
    TEST_ASSERT_FALSE(parse_hex4((const unsigned char*)"123g", &result));
}

int CJSON_CDECL main(void)
{
    UNITY_BEGIN();
    RUN_TEST(parse_hex4_should_parse_all_combinations);
    RUN_TEST(parse_hex4_should_parse_mixed_case);
    RUN_TEST(parse_hex4_should_reject_invalid_digits);
    return UNITY_END();
}
