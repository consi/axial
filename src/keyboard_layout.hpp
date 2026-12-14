#pragma once

namespace sn {
// Key codes (virtual key positions) that type the zoom-in and zoom-out
// characters in a keyboard layout, and whether Shift is needed for each.
struct ZoomKeys {int in=24,out=27;bool inShift=false,outShift=false;}; // US: = and -
// Calls update on the main thread with the current layout's zoom keys, now
// and after every keyboard layout change. Call from the main thread; a layout
// without the characters leaves the previous keys in place.
void watchZoomKeys(void (*update)(ZoomKeys));
}
