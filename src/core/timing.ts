// Time base conversion between the original game and this port.
//
// The original advanced one game frame every 5 VSYNCs of the PC-9801 400-line mode
// (56.42 Hz), i.e. about 11.3 frames per second. All gameplay constants are expressed
// per original frame. This port runs a fixed 60 Hz step and advances "K original frames"
// per step, keeping every state variable in original units.

/** Duration of one original game frame in seconds (5 VSYNCs at 56.42 Hz). */
export const ORIG_FRAME_SEC = 5 / 56.42;

/** Fixed simulation step of this port in seconds. */
export const STEP_SEC = 1 / 60;

/** Number of original frames advanced per 60 Hz step (about 0.188). */
export const K = STEP_SEC / ORIG_FRAME_SEC;

/** Original VSYNC rate, used for sound envelopes. */
export const VSYNC_HZ = 56.42;
