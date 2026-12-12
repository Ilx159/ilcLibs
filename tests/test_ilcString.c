#define ILCSTRING_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcString.h"
#include "ilcTypes.h"

test(string_new_free) {
  str_t s = strNew("hello");
  assertEq(s.length, (size_t)5);
  assertStrEq(s.data, "hello");
  strFree(&s);
  assertNull(s.data);
  assertEq(s.length, (size_t)0);
}

test(string_copy) {
  str_t a = strNew("copy me");
  str_t b = strCopy(a);
  assertStrEq(b.data, "copy me");
  assertEq(b.length, a.length);
  assertTrue(b.data != a.data);
  strFree(&a);
  strFree(&b);
}

test(string_append) {
  str_t s = strNew("foo");
  strAppend(&s, "bar");
  assertStrEq(s.data, "foobar");
  assertEq(s.length, (size_t)6);
  strFree(&s);
}

test(string_strip) {
  str_t s = strNew("a-b-c");
  strStrip(&s, '-');
  assertStrEq(s.data, "abc");
  assertEq(s.length, (size_t)3);
  strFree(&s);
}

test(string_split) {
  str_t s = strNew("a,b,c");
  size_t count;
  str_t *parts = strSplit(&s, ',', &count);
  assertEq(count, (size_t)3);
  assertStrEq(parts[0].data, "a");
  assertStrEq(parts[1].data, "b");
  assertStrEq(parts[2].data, "c");
  for (size_t i = 0; i < count; i++)
    strFree(&parts[i]);
  free(parts);
  strFree(&s);
}

test(string_trim) {
  str_t s = strNew("  hello  ");
  strTrim(&s);
  assertStrEq(s.data, "hello");
  assertEq(s.length, (size_t)5);
  strFree(&s);
}

test(string_trim_empty) {
  str_t s = strNew("");
  strTrim(&s);
  assertEq(s.length, (size_t)0);
  strFree(&s);
}

test(string_contains) {
  str_t s = strNew("hello world");
  size_t pos = strContains(&s, "world");
  assertTrue(pos != (size_t)-1);
  assertEq(pos, (size_t)6);
  pos = strContains(&s, "xyz");
  assertEq(pos, (size_t)-1);
  strFree(&s);
}

test(string_start_with) {
  str_t s = strNew("hello world");
  assertTrue(strStartWith(&s, "hello"));
  assertTrue(!strStartWith(&s, "world"));
  strFree(&s);
}

test(string_find) {
  str_t s = strNew("abracadabra");
  size_t size;
  size_t *pos = strFind(&s, 'a', &size);
  assertEq(size, (size_t)5);
  assertEq(pos[0], (size_t)0);
  assertEq(pos[1], (size_t)3);
  assertEq(pos[2], (size_t)5);
  assertEq(pos[3], (size_t)7);
  assertEq(pos[4], (size_t)10);
  free(pos);
  strFree(&s);
}

test(string_end_with) {
  str_t s = strNew("hello world");
  assertTrue(strEndWith(&s, "world"));
  assertTrue(!strEndWith(&s, "hello"));
  assertTrue(!strEndWith(&s, "xyz"));
  strFree(&s);

  str_t t = strNew("ab");
  assertTrue(!strEndWith(&t, "abc")); // dest longer than str
  strFree(&t);
}

test(string_split_edge) {
  str_t s = strNew("a,,b,");
  size_t count;
  str_t *parts = strSplit(&s, ',', &count);
  assertEq(count, (size_t)4);
  assertStrEq(parts[0].data, "a");
  assertStrEq(parts[1].data, "");
  assertStrEq(parts[2].data, "b");
  assertStrEq(parts[3].data, "");
  for (size_t i = 0; i < count; i++)
    strFree(&parts[i]);
  free(parts);
  strFree(&s);
}

test(string_trim_all_spaces) {
  str_t s = strNew("   ");
  strTrim(&s);
  assertEq(s.length, (size_t)0);
  assertStrEq(s.data, "");
  strFree(&s);
}

int main() {
  runTest(string_new_free);
  runTest(string_copy);
  runTest(string_append);
  runTest(string_strip);
  runTest(string_split);
  runTest(string_trim);
  runTest(string_trim_empty);
  runTest(string_contains);
  runTest(string_start_with);
  runTest(string_find);
  runTest(string_end_with);
  runTest(string_split_edge);
  runTest(string_trim_all_spaces);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
