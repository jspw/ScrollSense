#include "CScrollHID.h"
#include <CoreFoundation/CoreFoundation.h>

// IOHIDEvent is an opaque type. Forward-declare it to match the system typedef.
typedef struct __IOHIDEvent *IOHIDEventRef;

// Private IOKit / CoreGraphics symbols. These are exported by the frameworks
// but have no public header, so we declare them ourselves.
extern IOHIDEventRef CGEventCopyIOHIDEvent(CGEventRef event);
extern double IOHIDEventGetFloatValue(IOHIDEventRef event, uint32_t field);
extern void IOHIDEventSetFloatValue(IOHIDEventRef event, uint32_t field, double value);

// Field selectors from <IOKit/hid/IOHIDEventField.h>:
//   IOHIDEventFieldBase(type) == (type << 16); kIOHIDEventTypeScroll == 6
#define SS_IOHID_SCROLL_X (6 << 16)        // kIOHIDEventFieldScrollX
#define SS_IOHID_SCROLL_Y ((6 << 16) + 1)  // kIOHIDEventFieldScrollY

bool ss_copy_iohid_scroll(CGEventRef event, double *x, double *y) {
    IOHIDEventRef hid = CGEventCopyIOHIDEvent(event);
    if (!hid) {
        return false;
    }
    *x = IOHIDEventGetFloatValue(hid, SS_IOHID_SCROLL_X);
    *y = IOHIDEventGetFloatValue(hid, SS_IOHID_SCROLL_Y);
    CFRelease(hid);  // CGEventCopyIOHIDEvent returns a +1 reference
    return true;
}

void ss_set_iohid_scroll(CGEventRef event, double x, double y) {
    IOHIDEventRef hid = CGEventCopyIOHIDEvent(event);
    if (!hid) {
        return;
    }
    IOHIDEventSetFloatValue(hid, SS_IOHID_SCROLL_X, x);
    IOHIDEventSetFloatValue(hid, SS_IOHID_SCROLL_Y, y);
    CFRelease(hid);
}
