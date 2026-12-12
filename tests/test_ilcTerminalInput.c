#define ILCTERMINALINPUT_IMPLEMENTATION
#include "ilcTest.h"
#include "ilcTerminalInput.h"

// Only the raw-mode-disabled path is safe to test here: enabling raw mode
// would touch the real terminal (or die on a non-TTY) and ilcInput() blocks
// waiting for stdin. Those need a pty harness.

test(sinput_disabled_without_raw_mode) {
  // ver == 0: ilcSInput must refuse and return -1 without reading stdin
  assertEq(ilcSInput(), (char)-1);
  assertEq(ilcSInput(), (char)-1); // still disabled, same result
}

int main() {
  runTest(sinput_disabled_without_raw_mode);
  testSummary();
  return _tFailed > 0 ? 1 : 0;
}
