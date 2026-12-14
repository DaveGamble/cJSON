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

/* JSON Apply Merge tests: */
static const char *merges[15][3] =
{
    {"{\"a\":\"b\"}", "{\"a\":\"c\"}", "{\"a\":\"c\"}"},
    {"{\"a\":\"b\"}", "{\"b\":\"c\"}", "{\"a\":\"b\",\"b\":\"c\"}"},
    {"{\"a\":\"b\"}", "{\"a\":null}", "{}"},
    {"{\"a\":\"b\",\"b\":\"c\"}", "{\"a\":null}", "{\"b\":\"c\"}"},
    {"{\"a\":[\"b\"]}", "{\"a\":\"c\"}", "{\"a\":\"c\"}"},
    {"{\"a\":\"c\"}", "{\"a\":[\"b\"]}", "{\"a\":[\"b\"]}"},
    {"{\"a\":{\"b\":\"c\"}}", "{\"a\":{\"b\":\"d\",\"c\":null}}", "{\"a\":{\"b\":\"d\"}}"},
    {"{\"a\":[{\"b\":\"c\"}]}", "{\"a\":[1]}", "{\"a\":[1]}"},
    {"[\"a\",\"b\"]", "[\"c\",\"d\"]", "[\"c\",\"d\"]"},
    {"{\"a\":\"b\"}", "[\"c\"]", "[\"c\"]"},
    {"{\"a\":\"foo\"}", "null", "null"},
    {"{\"a\":\"foo\"}", "\"bar\"", "\"bar\""},
    {"{\"e\":null}", "{\"a\":1}", "{\"e\":null,\"a\":1}"},
    {"[1,2]", "{\"a\":\"b\",\"c\":null}", "{\"a\":\"b\"}"},
    {"{}","{\"a\":{\"bb\":{\"ccc\":null}}}", "{\"a\":{\"bb\":{}}}"}
};

static void json_pointer_tests(void)
{
    cJSON *root = NULL;
    const char *json=
        "{"
        "\"foo\": [\"bar\", \"baz\"],"
        "\"\": 0,"
        "\"a/b\": 1,"
        "\"c%d\": 2,"
        "\"e^f\": 3,"
        "\"g|h\": 4,"
        "\"i\\\\j\": 5,"
        "\"k\\\"l\": 6,"
        "\" \": 7,"
        "\"m~n\": 8"
        "}";

    root = cJSON_Parse(json);

    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, ""), root);
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/foo"), cJSON_GetObjectItem(root, "foo"));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/foo/0"), cJSON_GetObjectItem(root, "foo")->child);
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/foo/0"), cJSON_GetObjectItem(root, "foo")->child);
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/"), cJSON_GetObjectItem(root, ""));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/a~1b"), cJSON_GetObjectItem(root, "a/b"));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/c%d"), cJSON_GetObjectItem(root, "c%d"));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/c^f"), cJSON_GetObjectItem(root, "c^f"));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/c|f"), cJSON_GetObjectItem(root, "c|f"));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/i\\j"), cJSON_GetObjectItem(root, "i\\j"));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/k\"l"), cJSON_GetObjectItem(root, "k\"l"));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/ "), cJSON_GetObjectItem(root, " "));
    TEST_ASSERT_EQUAL_PTR(cJSONUtils_GetPointer(root, "/m~0n"), cJSON_GetObjectItem(root, "m~n"));

    cJSON_Delete(root);
}

static void misc_tests(void)
{
    /* Misc tests */
    int numbers[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    cJSON *object = NULL;
    cJSON *object1 = NULL;
    cJSON *object2 = NULL;
    cJSON *object3 = NULL;
    cJSON *object4 = NULL;
    cJSON *nums = NULL;
    cJSON *num6 = NULL;
    char *pointer = NULL;

    printf("JSON Pointer construct\n");
    object = cJSON_CreateObject();
    nums = cJSON_CreateIntArray(numbers, 10);
    num6 = cJSON_GetArrayItem(nums, 6);
    cJSON_AddItemToObject(object, "numbers", nums);

    pointer = cJSONUtils_FindPointerFromObjectTo(object, num6);
    TEST_ASSERT_EQUAL_STRING("/numbers/6", pointer);
    free(pointer);

    pointer = cJSONUtils_FindPointerFromObjectTo(object, nums);
    TEST_ASSERT_EQUAL_STRING("/numbers", pointer);
    free(pointer);

    pointer = cJSONUtils_FindPointerFromObjectTo(object, object);
    TEST_ASSERT_EQUAL_STRING("", pointer);
    free(pointer);

    object1 = cJSON_CreateObject();
    object2 = cJSON_CreateString("m~n");
    cJSON_AddItemToObject(object1, "m~n", object2);
    pointer = cJSONUtils_FindPointerFromObjectTo(object1, object2);
    TEST_ASSERT_EQUAL_STRING("/m~0n",pointer);
    free(pointer);

    object3 = cJSON_CreateObject();
    object4 = cJSON_CreateString("m/n");
    cJSON_AddItemToObject(object3, "m/n", object4);
    pointer = cJSONUtils_FindPointerFromObjectTo(object3, object4);
    TEST_ASSERT_EQUAL_STRING("/m~1n",pointer);
    free(pointer);

    cJSON_Delete(object);
    cJSON_Delete(object1);
    cJSON_Delete(object3);
}

static void sort_tests(void)
{
    /* Misc tests */
    const char *random = "QWERTYUIOPASDFGHJKLZXCVBNM";
    char buf[2] = {'\0', '\0'};
    cJSON *sortme = NULL;
    size_t i = 0;
    cJSON *current_element = NULL;

    /* JSON Sort test: */
    sortme = cJSON_CreateObject();
    for (i = 0; i < 26; i++)
    {
        buf[0] = random[i];
        cJSON_AddItemToObject(sortme, buf, cJSON_CreateNumber(1));
    }

    cJSONUtils_SortObject(sortme);

    /* check sorting */
    current_element = sortme->child->next;
    for (i = 1; (i < 26) && (current_element != NULL) && (current_element->prev != NULL); i++)
    {
        TEST_ASSERT_TRUE(current_element->string[0] >= current_element->prev->string[0]);
        current_element = current_element->next;
    }

    cJSON_Delete(sortme);
}

static void merge_tests(void)
{
    size_t i = 0;
    char *patchtext = NULL;
    char *after = NULL;

    /* Merge tests: */
    printf("JSON Merge Patch tests\n");
    for (i = 0; i < 15; i++)
    {
        cJSON *object_to_be_merged = cJSON_Parse(merges[i][0]);
        cJSON *patch = cJSON_Parse(merges[i][1]);
        patchtext = cJSON_PrintUnformatted(patch);
        object_to_be_merged = cJSONUtils_MergePatch(object_to_be_merged, patch);
        after = cJSON_PrintUnformatted(object_to_be_merged);
        TEST_ASSERT_EQUAL_STRING(merges[i][2], after);

        free(patchtext);
        free(after);
        cJSON_Delete(object_to_be_merged);
        cJSON_Delete(patch);
    }
}

static void merge_patch_should_not_read_freed_memory_when_patch_is_subtree(void)
{
    /* When patch is a subtree of target, merge_patch must duplicate the patch
     * before deleting target. Otherwise cJSON_Delete(target) frees the patch
     * memory and the subsequent cJSON_Duplicate reads freed memory (UAF).
     * See CVE candidate: heap-use-after-free in merge_patch (cJSON_Utils.c). */
    cJSON *target = cJSON_Parse("{\"a\":[1,2,3]}");
    cJSON *patch = cJSON_GetObjectItem(target, "a");
    cJSON *result = NULL;
    cJSON *first = NULL;
    cJSON *second = NULL;
    cJSON *third = NULL;

    TEST_ASSERT_NOT_NULL(target);
    TEST_ASSERT_NOT_NULL(patch);

    /* patch (array [1,2,3]) is a subtree of target. This used to trigger
     * heap-use-after-free under AddressSanitizer before the fix. */
    result = cJSONUtils_MergePatch(target, patch);
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_TRUE(cJSON_IsArray(result));
    TEST_ASSERT_EQUAL_INT(3, cJSON_GetArraySize(result));

    first = cJSON_GetArrayItem(result, 0);
    second = cJSON_GetArrayItem(result, 1);
    third = cJSON_GetArrayItem(result, 2);
    TEST_ASSERT_EQUAL_INT(1, first->valueint);
    TEST_ASSERT_EQUAL_INT(2, second->valueint);
    TEST_ASSERT_EQUAL_INT(3, third->valueint);

    cJSON_Delete(result);
}

static void generate_merge_tests(void)
{
    size_t i = 0;
    char *patchedtext = NULL;

    /* Generate Merge tests: */
    for (i = 0; i < 15; i++)
    {
        cJSON *from = cJSON_Parse(merges[i][0]);
        cJSON *to = cJSON_Parse(merges[i][2]);
        cJSON *patch = cJSONUtils_GenerateMergePatch(from,to);
        from = cJSONUtils_MergePatch(from,patch);
        patchedtext = cJSON_PrintUnformatted(from);
        TEST_ASSERT_EQUAL_STRING(merges[i][2], patchedtext);

        cJSON_Delete(from);
        cJSON_Delete(to);
        cJSON_Delete(patch);
        free(patchedtext);
    }
}

static void sort_object_should_preserve_tail_prev_pointer(void)
{
    /* 3-key unsorted object: deleting interior key pointed to by stale child->prev
     * followed by cJSON_AddItemToObject triggered a heap-use-after-free in suffix_object. */
    cJSON *obj3 = cJSON_Parse("{\"a\":1,\"c\":2,\"b\":3}");
    char *printed = NULL;

    TEST_ASSERT_NOT_NULL(obj3);
    cJSONUtils_SortObject(obj3);
    TEST_ASSERT_NOT_NULL(obj3->child);
    TEST_ASSERT_NOT_NULL(obj3->child->prev);
    TEST_ASSERT_EQUAL_STRING("c", obj3->child->prev->string);
    TEST_ASSERT_NULL(obj3->child->prev->next);

    cJSON_DeleteItemFromObject(obj3, "b");
    TEST_ASSERT_TRUE(cJSON_AddItemToObject(obj3, "d", cJSON_CreateNumber(4)));
    printed = cJSON_PrintUnformatted(obj3);
    TEST_ASSERT_NOT_NULL(printed);
    TEST_ASSERT_EQUAL_STRING("{\"a\":1,\"c\":2,\"d\":4}", printed);
    free(printed);
    cJSON_Delete(obj3);

    /* 2-key unsorted object: child->prev became NULL, silently dropping appended items. */
    {
        cJSON *obj2 = cJSON_Parse("{\"b\":1,\"a\":2}");
        TEST_ASSERT_NOT_NULL(obj2);
        cJSONUtils_SortObjectCaseSensitive(obj2);
        TEST_ASSERT_TRUE(cJSON_AddItemToObject(obj2, "c", cJSON_CreateNumber(3)));
        printed = cJSON_PrintUnformatted(obj2);
        TEST_ASSERT_NOT_NULL(printed);
        TEST_ASSERT_EQUAL_STRING("{\"a\":2,\"b\":1,\"c\":3}", printed);
        free(printed);
        cJSON_Delete(obj2);
    }

    /* Empty and single-key objects. */
    {
        cJSON *empty = cJSON_CreateObject();
        cJSON *single = cJSON_Parse("{\"a\":1}");
        TEST_ASSERT_NOT_NULL(empty);
        TEST_ASSERT_NOT_NULL(single);
        cJSONUtils_SortObject(empty);
        cJSONUtils_SortObject(single);
        TEST_ASSERT_TRUE(cJSON_AddItemToObject(empty, "x", cJSON_CreateNumber(1)));
        TEST_ASSERT_TRUE(cJSON_AddItemToObject(single, "b", cJSON_CreateNumber(2)));
        cJSON_Delete(empty);
        cJSON_Delete(single);
    }

    /* GenerateMergePatch (which sorts both inputs) followed by MergePatchCaseSensitive. */
    {
        cJSON *from = cJSON_Parse("{\"c\":1,\"b\":2,\"a\":3}");
        cJSON *to = cJSON_Parse("{\"b\":null,\"d\":4}");
        cJSON *mp = NULL;
        cJSON *merged = NULL;
        TEST_ASSERT_NOT_NULL(from);
        TEST_ASSERT_NOT_NULL(to);
        mp = cJSONUtils_GenerateMergePatch(from, to);
        merged = cJSONUtils_MergePatchCaseSensitive(from, mp != NULL ? mp : to);
        TEST_ASSERT_NOT_NULL(merged);
        cJSON_Delete(mp);
        cJSON_Delete(to);
        cJSON_Delete(merged);
    }
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(json_pointer_tests);
    RUN_TEST(misc_tests);
    RUN_TEST(sort_tests);
    RUN_TEST(sort_object_should_preserve_tail_prev_pointer);
    RUN_TEST(merge_tests);
    RUN_TEST(merge_patch_should_not_read_freed_memory_when_patch_is_subtree);
    RUN_TEST(generate_merge_tests);

    return UNITY_END();
}
