<div align="center">
  <p>
    <a align="center">
      <img width="auto" src="imgs/logo.png"></a>
  </p>
</div>

# Portal: Revolution VR Mod
[<img src="https://www.paypalobjects.com/en_US/DK/i/btn/btn_donateCC_LG.gif" align="right" />](https://www.paypal.com/donate/?hosted_button_id=HLFSYXSE3SDVE)

## Things that work
* Stereo view, head tracking, roomscale
* Portals, smoke and glass render correctly
* Menu as headset overlay: laser pointer or stick
* Walking where the controller points; snap or smooth turning; jumping, crouching
* Portal gun in your hand: aim laser or dot, shots from the muzzle
* Picking up cubes
* Chell's arms and hands follow your controllers; press buttons by hand or with the gun*
* Chell has your body height and crouches with you (not when seated)*
* View turns with the portal you pass through*
* Comfort options, see [If you feel sick](#if-you-feel-sick)
* HUD, hints and subtitles in the headset*; hints show your controller's buttons
* Controller vibration: portal gun, damage, button presses*
* VR tab in the game's settings, all languages of the game

\* can be switched off or adjusted on the VR tab

## Known issues
* Low frame rate: lower the anti-aliasing (MSAA) in the game's video settings. The game often picks 8× by itself, which in VR can halve the frame rate where portals are in view.
* After a snap turn, a held object such as a cube catches up a moment later.
* After quitting, a black square can stay in the headset for about 10 seconds. It is Steam's Desktop Game Theatre, not the mod.

Tested with Oculus Touch controllers. The bindings for Index and Vive Cosmos controllers are untested.

## How to use
1. Download and run [PortalRevolutionVR-Setup.exe](https://github.com/stsichler/portal_revolution_vr/releases/latest/download/PortalRevolutionVR-Setup.exe). It finds the game folder itself.
   - The setup isn't signed, so Windows SmartScreen can warn: click "More info", then "Run anyway".
   - Without the setup (e.g. on Linux): extract [PortalRevolutionVR.zip](https://github.com/stsichler/portal_revolution_vr/releases/latest/download/PortalRevolutionVR.zip) to `steamapps/common/Portal Revolution`; `Uninstall_Portal_Revolution_VR_Mod.cmd` removes it.
2. Start the game with SteamVR.
3. Adjust VR settings on the VR tab of the game's settings menu.

To remove the mod, uninstall "Portal: Revolution VR Mod" under Windows Settings > Apps. Updates keep your settings; the [version history](https://stsichler.github.io/portal_revolution_vr/history.html) shows what changed since your version. An update of the game can break the mod.

Windows Defender can flag `d3d11.dll` as a potential threat. This is a false alarm: the mod takes the place of a system DLL and hooks functions of the game, as malware also does. If it gets blocked, allow it under Windows Security > Virus & threat protection > Protection history, or build the mod yourself from this source code. Only download it from this page.

## Controls
| Oculus Touch | In the game | In the menu |
|---|---|---|
| Left stick | Walk, click to recenter | Navigate |
| Right stick | Turn | |
| Right trigger | Blue portal | Click with the laser, hold to drag |
| Right grip | Orange portal | |
| A | Jump | Select |
| B | Use, pick up | Back |
| Y | Pause menu | Back |
| Left grip | Crouch | |

You can change them in SteamVR's controller bindings: in the action set named like your choice on the VR tab (portal gun hand, walk stick).

## Playing left-handed or seated
Change these on the VR tab of the game's settings or in `Portal Revolution/VR/config.txt`.
* `LeftHanded=true`: the portal gun and the buttons change hands.
* `WalkWithRightStick=true`: the right stick walks, the left one turns.
* `HeadOrientedWalking=true`: the stick walks where you look, not where the hand points.
* `SeatedMode=true`: for playing seated, also in a wheelchair. Roomscale keeps working.
* `BodyHeight=170`: your body height (cm). Chell is as tall as you; seated, you see as if you stood.

## If you feel sick
Change these on the VR tab of the game's settings or in `Portal Revolution/VR/config.txt`, one after the other. They apply at once, no restart needed.
1. `ApplyPitchAndRollPortalRotationOffset=false`: the view stays upright when you pass through a portal.
2. `VignetteWalking=0.8`: darkens the edges of your view while you walk with the stick.
3. Leave `SnapTurning=true`: the view jumps when you turn. With `false` it turns smoothly, and `VignetteTurning` darkens the edges meanwhile.

## Problems
Please [open an issue](https://github.com/stsichler/portal_revolution_vr/issues) right after the game ended and attach `prvr_debug.log` from the game folder. It starts over with each game start. It can contain your Windows user name, so check it first. For more details in it, add `-prvr_verbose` to the game's launch options. If the arms cause trouble, switch them off on the VR tab (`Arms=false`).

## Listed on
[UnflatVR](https://unflatvr.com/game/pcvr/portal-revolution-vr-mod-stefan-sichler/) · [PCVR Central](https://pcvrcentral.com/mods/portal-2-portal-revolution-vr)

## Build instructions
1. Clone the repository
2. Open `portal_revolution_vr.sln`, set to x64 (Debug, Release or RelWithDebInfo), build

After building, `d3d11.dll` is copied to `Portal Revolution/bin/win64` (default Steam path), so the game must not be running. Then `tools/package-release.ps1` makes the ZIP and, with [Inno Setup 6](https://jrsoftware.org/isinfo.php), the setup.

## Acknowledgements
Thanks to [Second Face Software](https://store.steampowered.com/app/601360/Portal_Revolution/) for Portal: Revolution and to the [Strata Source](https://stratasource.org) team for its engine. This mod is unofficial and not endorsed by either of them. If you are one of them and object to something here, please open an issue.

Based on the [L4D2 VR Mod](https://github.com/sd805/l4d2vr) from sd805 and the [Portal 2 VR Mod](https://github.com/Gistix/portal2vr) from Gistix, with Portal Reloaded adaptions from [Scriptor25](https://github.com/Scriptor25). The port to Portal: Revolution was done almost entirely by [Claude Code](https://claude.com/claude-code) from Anthropic. Earlier history: [portal_reloaded_vr](https://github.com/stsichler/portal_reloaded_vr).

Uses code from [VirtualFortress2](https://github.com/PinkMilkProductions/VirtualFortress2), [gmcl_openvr](https://github.com/Planimeter/gmcl_openvr/) and [source-sdk-2013](https://github.com/ValveSoftware/source-sdk-2013/).

## License
The mod's code is licensed under the [GNU GPL v3](COPYING), like [portal2vr](https://github.com/Gistix/portal2vr) it is based on. Exceptions:
* `src/sdk/`: Valve's [Source 1 SDK License](src/sdk/LICENSE.txt) with its [third-party notices](src/sdk/thirdpartylegalnotices.txt). It allows distribution only for free, so this mod must stay free of charge.
* The Portal: Revolution logo (`imgs/logo.png`, `package-files/portal_revolution_vr_capsule.png`) isn't covered by the GPL and belongs to the game's makers.
* l4d2vr, VirtualFortress2 and gmcl_openvr state no license; their authors keep their rights. If you are one of them and object to something here, please open an issue.

## Third-party licenses
* [MinHook](https://github.com/TsudaKageyu/minhook): Copyright (C) 2009-2017 Tsuda Kageyu; Hacker Disassembler Engine: Copyright (c) 2008-2009 Vyacheslav Patkov. BSD 2-Clause License, see [thirdparty/minhook/LICENSE.txt](thirdparty/minhook/LICENSE.txt).
* [OpenVR](https://github.com/ValveSoftware/openvr): Copyright (c) 2015, Valve Corporation. BSD 3-Clause License, see [thirdparty/openvr/LICENSE](thirdparty/openvr/LICENSE).
