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
#include "../cJSON_Utils.h"

static void cjson_utils_functions_shouldnt_crash_with_null_pointers(void)
{
    cJSON *item = cJSON_CreateString("item");
    TEST_ASSERT_NOT_NULL(item);

    TEST_ASSERT_NULL(cJSONUtils_GetPointer(item, NULL));
    TEST_ASSERT_NULL(cJSONUtils_GetPointer(NULL, "pointer"));
    TEST_ASSERT_NULL(cJSONUtils_GetPointerCaseSensitive(NULL, "pointer"));
    TEST_ASSERT_NULL(cJSONUtils_GetPointerCaseSensitive(item, NULL));
    TEST_ASSERT_NULL(cJSONUtils_GeneratePatches(item, NULL));
    TEST_ASSERT_NULL(cJSONUtils_GeneratePatches(NULL, item));
    TEST_ASSERT_NULL(cJSONUtils_GeneratePatchesCaseSensitive(item, NULL));
    TEST_ASSERT_NULL(cJSONUtils_GeneratePatchesCaseSensitive(NULL, item));
    cJSONUtils_AddPatchToArray(item, "path", "add", NULL);
    cJSONUtils_AddPatchToArray(item, "path", NULL, item);
    cJSONUtils_AddPatchToArray(item, NULL, "add", item);
    cJSONUtils_AddPatchToArray(NULL, "path", "add", item);
    cJSONUtils_ApplyPatches(item, NULL);
    cJSONUtils_ApplyPatches(NULL, item);
    cJSONUtils_ApplyPatchesCaseSensitive(item, NULL);
    cJSONUtils_ApplyPatchesCaseSensitive(NULL, item);
    TEST_ASSERT_NULL(cJSONUtils_MergePatch(item, NULL));
    item = cJSON_CreateString("item");
    TEST_ASSERT_NULL(cJSONUtils_MergePatchCaseSensitive(item, NULL));
    item = cJSON_CreateString("item");
    /* these calls are actually valid */
    /* cJSONUtils_MergePatch(NULL, item); */
    /* cJSONUtils_MergePatchCaseSensitive(NULL, item);*/
    /* cJSONUtils_GenerateMergePatch(item, NULL); */
    /* cJSONUtils_GenerateMergePatch(NULL, item); */
    /* cJSONUtils_GenerateMergePatchCaseSensitive(item, NULL); */
    /* cJSONUtils_GenerateMergePatchCaseSensitive(NULL, item); */

    TEST_ASSERT_NULL(cJSONUtils_FindPointerFromObjectTo(item, NULL));
    TEST_ASSERT_NULL(cJSONUtils_FindPointerFromObjectTo(NULL, item));
    cJSONUtils_SortObject(NULL);
    cJSONUtils_SortObjectCaseSensitive(NULL);

    cJSON_Delete(item);
}

static void json_pointer_should_reject_missing_leading_slash(void)
{
    cJSON *root = NULL;
    cJSON *patch = NULL;
    cJSON *expected = NULL;

    root = cJSON_Parse("{\"foo\": 1, \"bar\": 2}");
    TEST_ASSERT_NOT_NULL(root);

    /* Empty pointer resolves to root per RFC 6901 */
    TEST_ASSERT_EQUAL_PTR(root, cJSONUtils_GetPointer(root, ""));
    TEST_ASSERT_EQUAL_PTR(root, cJSONUtils_GetPointerCaseSensitive(root, ""));

    /* Non-empty pointers without a leading '/' must be rejected */
    TEST_ASSERT_NULL(cJSONUtils_GetPointer(root, "foo"));
    TEST_ASSERT_NULL(cJSONUtils_GetPointerCaseSensitive(root, "foo"));
    TEST_ASSERT_NULL(cJSONUtils_GetPointer(root, "foo/bar"));
    TEST_ASSERT_NULL(cJSONUtils_GetPointerCaseSensitive(root, "foo/bar"));

    /* JSON Patch operations with malformed paths must fail and not mutate root */
    patch = cJSON_Parse("[{\"op\": \"remove\", \"path\": \"ignored/bar\"}]");
    TEST_ASSERT_NOT_NULL(patch);
    TEST_ASSERT_NOT_EQUAL(0, cJSONUtils_ApplyPatches(root, patch));
    cJSON_Delete(patch);

    patch = cJSON_Parse("[{\"op\": \"add\", \"path\": \"ignored/baz\", \"value\": 3}]");
    TEST_ASSERT_NOT_NULL(patch);
    TEST_ASSERT_NOT_EQUAL(0, cJSONUtils_ApplyPatches(root, patch));
    cJSON_Delete(patch);

    patch = cJSON_Parse("[{\"op\": \"test\", \"path\": \"invalid\", \"value\": {\"foo\": 1, \"bar\": 2}}]");
    TEST_ASSERT_NOT_NULL(patch);
    TEST_ASSERT_NOT_EQUAL(0, cJSONUtils_ApplyPatches(root, patch));
    cJSON_Delete(patch);

    patch = cJSON_Parse("[{\"op\": \"copy\", \"from\": \"invalid\", \"path\": \"/copied\"}]");
    TEST_ASSERT_NOT_NULL(patch);
    TEST_ASSERT_NOT_EQUAL(0, cJSONUtils_ApplyPatches(root, patch));
    cJSON_Delete(patch);

    expected = cJSON_Parse("{\"foo\": 1, \"bar\": 2}");
    TEST_ASSERT_NOT_NULL(expected);
    TEST_ASSERT_TRUE(cJSON_Compare(root, expected, true));

    cJSON_Delete(expected);
    cJSON_Delete(root);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(cjson_utils_functions_shouldnt_crash_with_null_pointers);
    RUN_TEST(json_pointer_should_reject_missing_leading_slash);

    return UNITY_END();
}
