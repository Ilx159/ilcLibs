#define ILCTOML_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcToml.h"
#include "ilcTypes.h"
#include <string.h>
#include <unistd.h>

test(toml_parse) {
  const char *path = "/tmp/ilc_test.toml";
  FILE *f = fopen(path, "w");
  fprintf(f, "[project]\n");
  fprintf(f, "name=\"myapp\"\n");
  fprintf(f, "version=\"1.0.0\"\n");
  fprintf(f, "\n");
  fprintf(f, "[build]\n");
  fprintf(f, "flags=\"-O2\"\n");
  fclose(f);

  toml_t toml = tomlOpen(path);
  assertEq(toml.numChunks, (size_t)2);

  char *name = tomlGet(&toml, "project", "name");
  assertNotNull(name);
  assertStrEq(name, "\"myapp\"");

  char *ver = tomlGet(&toml, "project", "version");
  assertNotNull(ver);
  assertStrEq(ver, "\"1.0.0\"");

  char *flags = tomlGet(&toml, "build", "flags");
  assertNotNull(flags);
  assertStrEq(flags, "\"-O2\"");

  tomlClose(&toml);
  unlink(path);
}

test(toml_get_chunk) {
  const char *path = "/tmp/ilc_test2.toml";
  FILE *f = fopen(path, "w");
  fprintf(f, "[section]\nkey=42\n");
  fclose(f);

  toml_t toml = tomlOpen(path);
  tomlChunk_t chunk = tomlGetChunk(&toml, "section");
  assertEq(chunk.numLines, (size_t)1);

  char *val = chunkGet(&chunk, "key");
  assertNotNull(val);
  assertStrEq(val, "42");

  tomlClose(&toml);
  unlink(path);
}

test(toml_missing_key) {
  const char *path = "/tmp/ilc_test3.toml";
  FILE *f = fopen(path, "w");
  fprintf(f, "[x]\na=1\n");
  fclose(f);

  toml_t toml = tomlOpen(path);
  char *val = tomlGet(&toml, "x", "nonexistent");
  assertNull(val);

  tomlClose(&toml);
  unlink(path);
}

test(toml_missing_chunk) {
  const char *path = "/tmp/ilc_test4.toml";
  FILE *f = fopen(path, "w");
  fprintf(f, "[x]\na=1\n");
  fclose(f);

  toml_t toml = tomlOpen(path);
  tomlChunk_t chunk = tomlGetChunk(&toml, "y");
  assertEq(chunk.numLines, (size_t)0);

  tomlClose(&toml);
  unlink(path);
}

test(toml_multiline) {
  const char *path = "/tmp/ilc_test5.toml";
  FILE *f = fopen(path, "w");
  fprintf(f, "[deps]\nlib1=\"a\"\nlib2=\"b\"\nlib3=\"c\"\n");
  fclose(f);

  toml_t toml = tomlOpen(path);
  assertEq(toml.numChunks, (size_t)1);

  char *lib2 = tomlGet(&toml, "deps", "lib2");
  assertStrEq(lib2, "\"b\"");

  tomlClose(&toml);
  unlink(path);
}

test(toml_empty_file) {
  const char *path = "/tmp/ilc_test_empty.toml";
  FILE *f = fopen(path, "w");
  fclose(f);

  toml_t toml = tomlOpen(path);
  assertEq(toml.numChunks, (size_t)0);
  tomlClose(&toml);
  unlink(path);
}

test(toml_key_before_section) {
  const char *path = "/tmp/ilc_test_orphan.toml";
  FILE *f = fopen(path, "w");
  fprintf(f, "orphan=1\n[sec]\nk=2\n");
  fclose(f);

  toml_t toml = tomlOpen(path);
  assertEq(toml.numChunks, (size_t)1); // orphan line is ignored
  assertStrEq(tomlGet(&toml, "sec", "k"), "2");
  assertNull(tomlGet(&toml, "sec", "orphan"));
  tomlClose(&toml);
  unlink(path);
}

test(toml_section_no_lines) {
  const char *path = "/tmp/ilc_test_onlysec.toml";
  FILE *f = fopen(path, "w");
  fprintf(f, "[only]\n");
  fclose(f);

  toml_t toml = tomlOpen(path);
  assertEq(toml.numChunks, (size_t)1);
  tomlChunk_t chunk = tomlGetChunk(&toml, "only");
  assertEq(chunk.numLines, (size_t)0);
  assertNull(chunkGet(&chunk, "any"));
  tomlClose(&toml);
  unlink(path);
}

int main() {
  runTest(toml_parse);
  runTest(toml_get_chunk);
  runTest(toml_missing_key);
  runTest(toml_missing_chunk);
  runTest(toml_multiline);
  runTest(toml_empty_file);
  runTest(toml_key_before_section);
  runTest(toml_section_no_lines);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
