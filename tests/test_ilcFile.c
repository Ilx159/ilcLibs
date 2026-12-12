#define ILCFILE_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcFile.h"
#include "ilcTypes.h"
#include <string.h>

test(file_exists) {
  const char *path = "/tmp/ilc_exists_test.txt";
  FILE *f = fopen(path, "w");
  fclose(f);
  assertTrue(fileExists(path));
  unlink(path);
  assertTrue(!fileExists(path));
}

test(file_create_delete) {
  const char *path = "/tmp/ilc_file_test.txt";
  FILE *f = fopen(path, "w");
  assertNotNull(f);
  fclose(f);
  assertTrue(fileExists(path));
  fileDelete(path);
  assertTrue(!fileExists(path));
}

test(file_rename) {
  const char *orig = "/tmp/ilc_rename_orig.txt";
  const char *newname = "ilc_rename_new.txt";
  FILE *f = fopen(orig, "w");
  fclose(f);

  char newpath[256];
  snprintf(newpath, sizeof(newpath), "/tmp/%s", newname);
  fileDelete(newpath);

  char orig_copy[256];
  snprintf(orig_copy, sizeof(orig_copy), "%s", orig);
  fileRename(orig_copy, (char*)newname);
  assertTrue(!fileExists(orig));
  assertTrue(fileExists(newpath));

  fileDelete(newpath);
}

test(file_move) {
  const char *orig = "/tmp/ilc_move_orig.txt";
  const char *dest = "/tmp/ilc_move_dest.txt";
  FILE *f = fopen(orig, "w");
  fclose(f);
  fileDelete(dest);

  fileMove(orig, dest);
  assertTrue(!fileExists(orig));
  assertTrue(fileExists(dest));

  fileDelete(dest);
}

test(file_open_close) {
  const char *path = "/tmp/ilc_open_test.txt";
  FILE *f = fopen(path, "w");
  fprintf(f, "hello");
  fclose(f);

  fileInfo_t fi = fileOpen((char*)path, "rb");
  assertNotNull(fi.file);
  assertEq(fi.size, (size_t)5);
  assertStrEq(fi.name, "ilc_open_test");
  assertStrEq(fi.ext, "txt");
  fileClose(&fi);
  assertNull(fi.file);

  fileDelete(path);
}

test(file_read) {
  const char *path = "/tmp/ilc_read_test.bin";
  u8 data[] = {0x01, 0x02, 0x03, 0x04};
  FILE *f = fopen(path, "wb");
  fwrite(data, 1, 4, f);
  fclose(f);

  fileInfo_t fi = fileOpen((char*)path, "rb");
  assertEq(fi.size, (size_t)4);

  u8 *buf = u8FileRead(&fi);
  assertNotNull(buf);
  assertEq(buf[0], 0x01);
  assertEq(buf[1], 0x02);
  assertEq(buf[2], 0x03);
  assertEq(buf[3], 0x04);
  free(buf);
  fileClose(&fi);
  fileDelete(path);
}

test(file_copy) {
  const char *src = "/tmp/ilc_copy_src.txt";
  const char *dst = "/tmp/ilc_copy_dst.txt";
  FILE *f = fopen(src, "w");
  fprintf(f, "copy test data");
  fclose(f);
  fileDelete(dst);

  fileInfo_t src_fi = fileOpen((char*)src, "rb");
  fileInfo_t dst_fi = fileCopy(src_fi, (char*)dst);
  assertNotNull(dst_fi.file);
  fileClose(&dst_fi);
  fileClose(&src_fi);
  assertTrue(fileExists(dst));

  fileInfo_t check = fileOpen((char*)dst, "rb");
  assertEq(check.size, (size_t)14);
  fileClose(&check);

  fileDelete(dst);
  fileDelete(src);
}

test(file_copy_collision) {
  const char *src = "/tmp/ilc_col_src.txt";
  const char *dst = "/tmp/ilc_col_dst.txt";
  const char *dst0 = "/tmp/ilc_col_dst.txt0";
  FILE *f = fopen(src, "w");
  fprintf(f, "collision");
  fclose(f);
  f = fopen(dst, "w"); // destination already exists
  fclose(f);
  fileDelete(dst0);

  fileInfo_t sfi = fileOpen((char*)src, "rb");
  fileInfo_t dfi = fileCopy(sfi, (char*)dst);
  assertNotNull(dfi.path);
  assertStrEq(dfi.path, dst0); // gets the "0" suffix
  assertTrue(fileExists(dst0));
  assertEq(dfi.size, (size_t)9);
  fileClose(&dfi);
  free(dfi.path); // always heap-owned since the strdup fix
  fileClose(&sfi);

  fileDelete(src);
  fileDelete(dst);
  fileDelete(dst0);
}

test(file_copy_no_ext) {
  const char *src = "/tmp/ilc_ne_src";
  const char *dst = "/tmp/ilc_ne_dst";
  FILE *f = fopen(src, "wb");
  fwrite("abc", 1, 3, f);
  fclose(f);
  fileDelete(dst);

  fileInfo_t sfi = fileOpen((char*)src, "rb");
  assertNull(sfi.ext);
  fileInfo_t dfi = fileCopy(sfi, (char*)dst);
  assertNotNull(dfi.file);
  assertNotNull(dfi.ext); // strdup(""), free() in fileClose must not crash
  assertStrEq(dfi.ext, "");
  assertEq(dfi.size, (size_t)3);
  fileClose(&dfi);
  free(dfi.path);
  fileClose(&sfi);
  assertTrue(fileExists(dst));

  fileDelete(src);
  fileDelete(dst);
}

test(file_rename_no_slash) {
  char path[] = "ilc_fake_name.txt"; // no '/' → must refuse, return 0
  assertEq(fileRename(path, "other.txt"), 0);
}

int main() {
  runTest(file_exists);
  runTest(file_create_delete);
  runTest(file_rename);
  runTest(file_move);
  runTest(file_open_close);
  runTest(file_read);
  runTest(file_copy);
  runTest(file_copy_collision);
  runTest(file_copy_no_ext);
  runTest(file_rename_no_slash);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
