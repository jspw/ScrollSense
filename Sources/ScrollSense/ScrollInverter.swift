import CScrollHID
import CoreGraphics
import Foundation

// MARK: - Scroll Inverter

/// Negates the scroll direction of a `CGEvent`, in place.
///
/// Discrete (mouse) and continuous (trackpad) events store their delta in
/// different fields, so each needs different fields flipped — matching how
/// Scroll Reverser does it. Over-negating a mouse event (touching the
/// point/fixed/IOHID fields) breaks it, so the branch is load-bearing.
///
/// Ordering is load-bearing too: on macOS 26 (Tahoe) the scroll fields are
/// coupled — setting the line delta rewrites the point and fixed-point deltas
/// (quantized) in the same event. A read-negate-set interleave therefore
/// re-reads values the previous set already negated and flips them back to the
/// original direction. Every field is snapshotted before the first mutation,
/// and the line deltas are written first so the later point/fixed writes land
/// the exact negated originals.
public enum ScrollInverter {

    public static func invert(_ event: CGEvent) {
        let line1 = event.getIntegerValueField(.scrollWheelEventDeltaAxis1)
        let line2 = event.getIntegerValueField(.scrollWheelEventDeltaAxis2)

        // Only continuous (trackpad) events carry precise data in the point,
        // fixed-point, and embedded IOHID fields. Discrete mice use the line
        // deltas alone.
        let isContinuous = event.getIntegerValueField(.scrollWheelEventIsContinuous) != 0
        guard isContinuous else {
            event.setIntegerValueField(.scrollWheelEventDeltaAxis1, value: -line1)
            event.setIntegerValueField(.scrollWheelEventDeltaAxis2, value: -line2)
            return
        }

        // Snapshot everything before any mutation (see ordering note above).
        let point1 = event.getIntegerValueField(.scrollWheelEventPointDeltaAxis1)
        let point2 = event.getIntegerValueField(.scrollWheelEventPointDeltaAxis2)
        let fixed1 = event.getDoubleValueField(.scrollWheelEventFixedPtDeltaAxis1)
        let fixed2 = event.getDoubleValueField(.scrollWheelEventFixedPtDeltaAxis2)
        var hidX = 0.0
        var hidY = 0.0
        let hasHID = ss_copy_iohid_scroll(event, &hidX, &hidY)

        event.setIntegerValueField(.scrollWheelEventDeltaAxis1, value: -line1)
        event.setIntegerValueField(.scrollWheelEventDeltaAxis2, value: -line2)
        event.setIntegerValueField(.scrollWheelEventPointDeltaAxis1, value: -point1)
        event.setIntegerValueField(.scrollWheelEventPointDeltaAxis2, value: -point2)
        event.setDoubleValueField(.scrollWheelEventFixedPtDeltaAxis1, value: -fixed1)
        event.setDoubleValueField(.scrollWheelEventFixedPtDeltaAxis2, value: -fixed2)

        // Apps read the trackpad scroll amount from the embedded IOHID event.
        // Write the negated ORIGINALS (not read-and-negate) so the result is
        // correct even where the CGEvent setters above wrote through to the
        // same backing IOHID event.
        if hasHID {
            ss_set_iohid_scroll(event, -hidX, -hidY)
        }
    }
}
