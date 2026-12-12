#define ILCDIR_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcDir.h"
#include "ilcTypes.h"
#include <string.h>

test(dir_get_current) {
  char *cwd = dirGetCurrent();
  assertNotNull(cwd);
  assertTrue(strlen(cwd) > 0);
  free(cwd);
}

test(dir_create_exists_delete) {
  const char *test_dir = "/tmp/ilc_test_dir";
  assertTrue(dirCreate(test_dir));
  assertTrue(dirExists(test_dir));
  dirDelete(test_dir);
  assertTrue(!dirExists(test_dir));
}

test(dir_list) {
  const char *test_dir = "/tmp/ilc_test_list";
  dirCreate(test_dir);
  pathsList_t list = dirList(test_dir, DONT_SHOW_HIDDEN);
  assertEq(list.numItems, (size_t)0);
  freePathsList(&list);
  dirDelete(test_dir);
}

test(dir_list_with_files) {
  const char *test_dir = "/tmp/ilc_test_list2";
  dirCreate(test_dir);

  char path1[256], path2[256];
  snprintf(path1, sizeof(path1), "%s/file1.txt", test_dir);
  snprintf(path2, sizeof(path2), "%s/file2.txt", test_dir);
  FILE *f1 = fopen(path1, "w");
  fclose(f1);
  FILE *f2 = fopen(path2, "w");
  fclose(f2);

  pathsList_t list = dirList(test_dir, DONT_SHOW_HIDDEN);
  assertEq(list.numItems, (size_t)2);
  freePathsList(&list);

  unlink(path1);
  unlink(path2);
  dirDelete(test_dir);
}

test(dir_recursive) {
  const char *test_dir = "/tmp/ilc_test_rec";
  const char *sub_dir = "/tmp/ilc_test_rec/sub";
  dirCreate(test_dir);
  dirCreate(sub_dir);

  char file1[256];
  snprintf(file1, sizeof(file1), "%s/a.txt", test_dir);
  FILE *f1 = fopen(file1, "w");
  fclose(f1);

  pathsList_t list = dirListRecursive(test_dir, DONT_SHOW_HIDDEN);
  assertTrue(list.numItems > 0);
  freePathsList(&list);

  unlink(file1);
  dirDelete(sub_dir);
  dirDelete(test_dir);
}

test(dir_open) {
  const char *test_dir = "/tmp/ilc_test_open";
  dirCreate(test_dir);
  dirInfo_t dir = dirOpen(test_dir);
  assertNotNull(dir.dir);
  free(dir.name);
  dirDelete(test_dir);
}

test(dir_list_hidden) {
  const char *test_dir = "/tmp/ilc_test_hidden";
  dirCreate(test_dir);

  char vis[256], hid[256];
  snprintf(vis, sizeof(vis), "%s/visible.txt", test_dir);
  snprintf(hid, sizeof(hid), "%s/.secret.txt", test_dir);
  fclose(fopen(vis, "w"));
  fclose(fopen(hid, "w"));

  pathsList_t l1 = dirList(test_dir, DONT_SHOW_HIDDEN);
  assertEq(l1.numItems, (size_t)1);
  freePathsList(&l1);

  pathsList_t l2 = dirList(test_dir, SHOW_HIDDEN);
  assertEq(l2.numItems, (size_t)2);
  freePathsList(&l2);

  unlink(vis);
  unlink(hid);
  dirDelete(test_dir);
}

test(dir_recursive_deep) {
  const char *d1 = "/tmp/ilc_rec_deep";
  const char *d2 = "/tmp/ilc_rec_deep/a";
  const char *d3 = "/tmp/ilc_rec_deep/a/b";
  dirCreate(d1);
  dirCreate(d2);
  dirCreate(d3);

  char f[256];
  snprintf(f, sizeof(f), "%s/deep.txt", d3);
  fclose(fopen(f, "w"));

  pathsList_t list = dirListRecursive(d1, DONT_SHOW_HIDDEN);
  // d1/a, d1/a/b, d1/a/b/deep.txt
  assertEq(list.numItems, (size_t)3);
  freePathsList(&list);

  unlink(f);
  dirDelete(d3);
  dirDelete(d2);
  dirDelete(d1);
}

int main() {
  runTest(dir_get_current);
  runTest(dir_create_exists_delete);
  runTest(dir_list);
  runTest(dir_list_with_files);
  runTest(dir_recursive);
  runTest(dir_open);
  runTest(dir_list_hidden);
  runTest(dir_recursive_deep);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
