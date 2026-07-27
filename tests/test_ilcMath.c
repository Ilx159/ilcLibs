#define ILCMATH_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcMath.h"
#include "ilcTypes.h"
#include <math.h>

test(math_clampf) {
  assertEq(clampf(5.0, 0.0, 10.0), 5.0);
  assertEq(clampf(-1.0, 0.0, 10.0), 0.0);
  assertEq(clampf(15.0, 0.0, 10.0), 10.0);
}

test(math_clampi) {
  assertEq(clampi(5, 0, 10), 5);
  assertEq(clampi(-1, 0, 10), 0);
  assertEq(clampi(15, 0, 10), 10);
}

test(math_absf) {
  assertEq(absf(5.0), 5.0);
  assertEq(absf(-5.0), 5.0);
  assertEq(absf(0.0), 0.0);
}

test(math_sin_cos) {
  ilcMathInit();
  assertEq(ilcSin(0), 0);
  assertEq(ilcSin(90), 1);
  assertEq(ilcCos(0), 1);
  assertTrue(ilcCos(90) > -0.01f && ilcCos(90) < 0.01f);
}

int main() {
  runTest(math_clampf);
  runTest(math_clampi);
  runTest(math_absf);
  runTest(math_sin_cos);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
