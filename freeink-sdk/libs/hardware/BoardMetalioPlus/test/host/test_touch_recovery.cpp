#include "MetalioPlusLogic.h"

#include <cassert>
#include <cstdint>

int main() {
  const uint8_t idle[7] = {};
  assert(freeink::metalio_plus::classifyFt6336Frame(idle, false, true) ==
         freeink::metalio_plus::Ft6336FrameAction::Process);
    assert(freeink::metalio_plus::classifyFt6336Frame(idle, true, true) ==
      freeink::metalio_plus::Ft6336FrameAction::Process);

  const uint8_t garbage[7] = {0, 0, 1, 0xE6, 0xE6, 0xE6, 0xE6};
  using Action = freeink::metalio_plus::Ft6336FrameAction;
  assert(freeink::metalio_plus::classifyFt6336Frame(garbage, false, true) == Action::Ignore);
  assert(freeink::metalio_plus::classifyFt6336Frame(garbage, true, false) == Action::Ignore);
  assert(freeink::metalio_plus::classifyFt6336Frame(garbage, true, true) == Action::Release);

  const uint8_t validContact[7] = {0, 0, 1, 0, 40, 0, 60};
  assert(freeink::metalio_plus::classifyFt6336Frame(validContact, true, true) == Action::Process);
}