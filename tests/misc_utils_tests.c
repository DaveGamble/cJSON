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

static void apply_patches_test_op_should_compare_raw_values(void)
{
    cJSON *doc = cJSON_CreateObject();
    cJSON *patches_eq = cJSON_CreateArray();
    cJSON *patches_ne = cJSON_CreateArray();
    cJSON *patches_null = cJSON_CreateArray();
    cJSON *raw_eq = cJSON_CreateRaw("123");
    cJSON *raw_ne = cJSON_CreateRaw("456");
    cJSON *raw_null = cJSON_CreateRaw("123");

    TEST_ASSERT_NOT_NULL(doc);
    TEST_ASSERT_NOT_NULL(patches_eq);
    TEST_ASSERT_NOT_NULL(patches_ne);
    TEST_ASSERT_NOT_NULL(patches_null);
    TEST_ASSERT_NOT_NULL(raw_eq);
    TEST_ASSERT_NOT_NULL(raw_ne);
    TEST_ASSERT_NOT_NULL(raw_null);
    cJSON_free(raw_null->valuestring);
    raw_null->valuestring = NULL;

    cJSON_AddItemToObject(doc, "r", cJSON_CreateRaw("123"));
    cJSONUtils_AddPatchToArray(patches_eq, "test", "/r", raw_eq);
    cJSONUtils_AddPatchToArray(patches_ne, "test", "/r", raw_ne);
    cJSONUtils_AddPatchToArray(patches_null, "test", "/r", raw_null);

    TEST_ASSERT_EQUAL_INT(0, cJSONUtils_ApplyPatches(doc, patches_eq));
    TEST_ASSERT_NOT_EQUAL(0, cJSONUtils_ApplyPatches(doc, patches_ne));
    TEST_ASSERT_NOT_EQUAL(0, cJSONUtils_ApplyPatches(doc, patches_null));

    cJSON_Delete(raw_null);
    cJSON_Delete(raw_ne);
    cJSON_Delete(raw_eq);
    cJSON_Delete(patches_null);
    cJSON_Delete(patches_ne);
    cJSON_Delete(patches_eq);
    cJSON_Delete(doc);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(cjson_utils_functions_shouldnt_crash_with_null_pointers);
    RUN_TEST(apply_patches_test_op_should_compare_raw_values);

    return UNITY_END();
}
