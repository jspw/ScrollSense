#ifndef C_SCROLL_HID_H
#define C_SCROLL_HID_H

#include <CoreGraphics/CoreGraphics.h>
#include <stdbool.h>

/// Read the scroll X/Y values carried in the CGEvent's embedded IOHID event.
///
/// For trackpad (continuous) scroll events, apps read the precise scroll amount
/// from the embedded IOHID event, not from the CGEvent delta fields. Reversing
/// scroll direction therefore requires flipping these fields too. Uses private
/// IOKit symbols that have no public Swift-importable header.
///
/// Returns false (leaving *x/*y untouched) when the event carries no embedded
/// IOHID event, e.g. a synthetic CGEvent.
bool ss_copy_iohid_scroll(CGEventRef event, double *x, double *y);

/// Overwrite the scroll X/Y values in the CGEvent's embedded IOHID event.
///
/// Callers snapshot the originals with ss_copy_iohid_scroll BEFORE mutating any
/// CGEvent scroll fields, then write the negated originals here — the CGEvent
/// setters may write through to the same backing IOHID event, so a
/// read-and-negate at this point could re-flip an already-negated value.
void ss_set_iohid_scroll(CGEventRef event, double x, double y);

#endif /* C_SCROLL_HID_H */
