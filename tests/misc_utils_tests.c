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

static void cjson_utils_apply_patches_should_handle_root_move_and_copy(void)
{
    cJSON *doc = NULL;
    cJSON *patch = NULL;
    cJSON *expected = NULL;

    /* root-level move from child path */
    doc = cJSON_Parse("{\"a\":{\"x\":1},\"b\":2}");
    patch = cJSON_Parse("[{\"op\":\"move\",\"from\":\"/a\",\"path\":\"\"}]");
    expected = cJSON_Parse("{\"x\":1}");
    TEST_ASSERT_NOT_NULL(doc);
    TEST_ASSERT_NOT_NULL(patch);
    TEST_ASSERT_NOT_NULL(expected);
    TEST_ASSERT_EQUAL_INT(0, cJSONUtils_ApplyPatchesCaseSensitive(doc, patch));
    TEST_ASSERT_TRUE(cJSON_Compare(doc, expected, true));
    TEST_ASSERT_NULL(doc->string);
    cJSON_Delete(doc);
    cJSON_Delete(patch);
    cJSON_Delete(expected);

    /* root-level copy from child path */
    doc = cJSON_Parse("{\"a\":[1,2],\"b\":3}");
    patch = cJSON_Parse("[{\"op\":\"copy\",\"from\":\"/a\",\"path\":\"\"}]");
    expected = cJSON_Parse("[1,2]");
    TEST_ASSERT_NOT_NULL(doc);
    TEST_ASSERT_NOT_NULL(patch);
    TEST_ASSERT_NOT_NULL(expected);
    TEST_ASSERT_EQUAL_INT(0, cJSONUtils_ApplyPatchesCaseSensitive(doc, patch));
    TEST_ASSERT_TRUE(cJSON_Compare(doc, expected, true));
    TEST_ASSERT_NULL(doc->string);
    cJSON_Delete(doc);
    cJSON_Delete(patch);
    cJSON_Delete(expected);

    /* root-level self-move and self-copy (no-op) */
    doc = cJSON_Parse("{\"k\":42}");
    patch = cJSON_Parse("[{\"op\":\"move\",\"from\":\"\",\"path\":\"\"},{\"op\":\"copy\",\"from\":\"\",\"path\":\"\"}]");
    expected = cJSON_Parse("{\"k\":42}");
    TEST_ASSERT_NOT_NULL(doc);
    TEST_ASSERT_NOT_NULL(patch);
    TEST_ASSERT_NOT_NULL(expected);
    TEST_ASSERT_EQUAL_INT(0, cJSONUtils_ApplyPatchesCaseSensitive(doc, patch));
    TEST_ASSERT_TRUE(cJSON_Compare(doc, expected, true));
    cJSON_Delete(doc);
    cJSON_Delete(patch);
    cJSON_Delete(expected);

    /* root-level move with missing or nonexistent "from" fails without mutating document */
    doc = cJSON_Parse("{\"k\":42}");
    patch = cJSON_Parse("[{\"op\":\"move\",\"from\":\"/missing\",\"path\":\"\"}]");
    expected = cJSON_Parse("{\"k\":42}");
    TEST_ASSERT_NOT_NULL(doc);
    TEST_ASSERT_NOT_NULL(patch);
    TEST_ASSERT_NOT_NULL(expected);
    TEST_ASSERT_EQUAL_INT(5, cJSONUtils_ApplyPatchesCaseSensitive(doc, patch));
    TEST_ASSERT_TRUE(cJSON_Compare(doc, expected, true));
    cJSON_Delete(doc);
    cJSON_Delete(patch);
    cJSON_Delete(expected);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(cjson_utils_functions_shouldnt_crash_with_null_pointers);
    RUN_TEST(cjson_utils_apply_patches_should_handle_root_move_and_copy);

    return UNITY_END();
}
