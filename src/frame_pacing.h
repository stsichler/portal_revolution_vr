#pragma once

// Under Wine with Steam Link, SteamVR has no reprojection on the PC (direct-mode driver, "async
// mode is not supported"). When the game misses the display rate, its frames alternate between one
// and two refresh intervals, and the headset showed single eyes far off, mostly the right one. At a
// steady rate (fps_max 45 at 90 Hz) there were none (Stefan, 2026-12-16). So under Wine the eyes go
// at the display rate divided by 1, 2 or 3, whichever the game keeps up with; as SteamVR does by
// itself on Windows.
namespace FramePacing
{
// Right before WaitGetPoses: waits so that it returns at the refresh the divisor asks for.
// active: in the game with eyes under Wine; hz: the headset's display rate (0: unknown).
void BeforeWaitGetPoses(bool active, float hz);
// Right after WaitGetPoses returned.
void AfterWaitGetPoses();
}
