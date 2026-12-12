#include "ilcTest.h"
#include "ilcTypes.h"

test(types_integer_sizes) {
  assertEq(sizeof(u8), (size_t)1);
  assertEq(sizeof(u16), (size_t)2);
  assertEq(sizeof(u32), (size_t)4);
  assertEq(sizeof(u64), (size_t)8);
  assertEq(sizeof(i8), (size_t)1);
  assertEq(sizeof(i16), (size_t)2);
  assertEq(sizeof(i32), (size_t)4);
  assertEq(sizeof(i64), (size_t)8);
}

test(types_float_sizes) {
  assertEq(sizeof(f32), (size_t)4);
  assertEq(sizeof(f64), (size_t)8);
}

test(types_signedness) {
  i8 neg = -1;
  assertTrue(neg < 0);
  u8 big = 255;
  assertEq(big, 255);
  i64 big_neg = -1234567890123LL;
  assertTrue(big_neg < 0);
}

test(types_vec2i) {
  vec2i v = {3, 7};
  assertEq(v.x, 3);
  assertEq(v.y, 7);
}

test(types_vec3f) {
  vec3f v = {1.5f, 2.5f, 3.5f};
  assertEq(v.x, 1.5f);
  assertEq(v.y, 2.5f);
  assertEq(v.z, 3.5f);
}

test(types_vec4) {
  vec4i vi = {1, 2, 3, 4};
  vec4f vf = {0.5f, 1.5f, 2.5f, 3.5f};
  assertEq(vi.w, 1);
  assertEq(vi.z, 4);
  assertEq(vf.w, 0.5f);
  assertEq(vf.z, 3.5f);
}

int main() {
  runTest(types_integer_sizes);
  runTest(types_float_sizes);
  runTest(types_signedness);
  runTest(types_vec2i);
  runTest(types_vec3f);
  runTest(types_vec4);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
