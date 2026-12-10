#pragma once
#include "openvr.h"
#include "vector.h"
#include <atomic>
#include <chrono>

#define MAX_STR_LEN 256

class Game;
struct ID3D11Texture2D;


struct TrackedDevicePoseData
{
	Vector TrackedDevicePos;
	QAngle TrackedDeviceAng;
};

// A D3D11 texture handed to OpenVR (vr::TextureType_DirectX).
struct SharedTextureHolder
{
	ID3D11Texture2D *m_Texture = nullptr;
	uint32_t m_Width = 0;
	uint32_t m_Height = 0;
	vr::Texture_t m_VRTexture = { nullptr, vr::TextureType_DirectX, vr::ColorSpace_Auto };
};

class VR
{
public:
	Game *m_Game = nullptr;

	vr::IVRSystem *m_System = nullptr;
	vr::IVRInput *m_Input = nullptr;
	vr::IVROverlay *m_Overlay = nullptr;

	vr::VROverlayHandle_t m_MainMenuHandle;
	vr::VROverlayHandle_t m_AimDotHandle = vr::k_ulOverlayHandleInvalid;
	vr::VROverlayHandle_t m_VignetteHandle = vr::k_ulOverlayHandleInvalid;
	vr::VROverlayHandle_t m_StartupHandle = vr::k_ulOverlayHandleInvalid; // the engine's startup video, before init()

	uint32_t m_RenderWidth = 0;
	uint32_t m_RenderHeight = 0;
	uint32_t MenuHeight() const; // of the part of the back buffer Panorama lays the menu out for
	float m_Aspect;
	float m_Fov;

	vr::VRTextureBounds_t m_TextureBounds[2];
	vr::TrackedDevicePose_t m_Poses[vr::k_unMaxTrackedDeviceCount];

	Vector m_EyeToHeadTransformPosLeft = { 0,0,0 };
	Vector m_EyeToHeadTransformPosRight = { 0,0,0 };

	Vector m_HmdForward;
	Vector m_HmdRight;
	Vector m_HmdUp;

	Vector m_LeftControllerForward;
	Vector m_LeftControllerRight;
	Vector m_LeftControllerUp;

	Vector m_RightControllerForward;
	Vector m_RightControllerRight;
	Vector m_RightControllerUp;

	Vector m_ViewmodelForward;
	Vector m_ViewmodelRight;
	Vector m_ViewmodelUp;

	QAngle m_HmdAngAbs;

	Vector m_HmdPosRelative = { 0,0,0 };

	Vector m_Center = { 0,0,0 };
	Vector m_SetupOrigin = { 0,0,0 };

	QAngle m_LeftControllerAngAbs;
	Vector m_LeftControllerPosRel = { 0, 0, 0 };
	Vector m_RightControllerPosRel;
	QAngle m_RightControllerAngAbs;

	Vector m_ViewmodelPosOffset;
	QAngle m_ViewmodelAngOffset;

	// Chell's hand (the arms in strata_hooks.cpp) follows the controller: it holds the gun's grip
	// as if the gun had the offset HandPosCustomOffset (config), by default so that the
	// controller's grip is in the palm (Stefan). GunPosCustomOffset moves only the gun; its
	// default is where the gun fits that hand (Stefan).
	static inline const Vector kHandPosDefaultOffset = { 8.5f, 7.8f, -11.0f };
	static inline const Vector kGunPosDefaultOffset = { 13.0f, 7.5f, -11.5f };
	Vector m_GunPosCustomOffset = kGunPosDefaultOffset; // Custom (from config) viewmodel position offset applied on top of hardcoded ones
	Vector m_HandPosCustomOffset = kHandPosDefaultOffset;
	Vector m_HandGunForward, m_HandGunRight, m_HandGunUp, m_HandGunPosOffset; // the gun as the hand holds it: idle, HandPosCustomOffset
    QAngle m_GunAngCustomOffset; // Custom (from config) viewmodel angle offset applied on top of hardcoded ones
    bool m_ViewmodelCarrying = false; // The portal gun holds an object, set by the Strata hooks
    float m_ViewmodelCarryWeight = 0.0f; // 0 = pose of the idle animation, 1 = of the carrying one
    std::chrono::steady_clock::time_point m_ViewmodelCarryTime;

	float m_Ipd;
	float m_EyeZ;

	SharedTextureHolder m_LeftEye; // the eyes the game renders this frame
	SharedTextureHolder m_RightEye;
	// Under Wine: the eyes of the frame before, submitted at the end of this one (SubmitEyesUnderWine)
	SharedTextureHolder m_PendingLeftEye;
	SharedTextureHolder m_PendingRightEye;
	struct ID3D11Query *m_EyesFinished = nullptr; // m_LeftEye/m_RightEye are finished on the GPU
	struct ID3D11Query *m_PendingEyesFinished = nullptr;
	vr::HmdMatrix34_t m_PendingEyesPose = {}; // the headset pose they were rendered for
	bool m_PendingEyes = false;
	SharedTextureHolder m_BackBufferCopy; // copy of the game's back buffer (menu overlay)
	SharedTextureHolder m_BlankTexture;
	SharedTextureHolder m_StartupCopy; // the window's part of the back buffer during the startup video

	// The VGUI HUD (subtitles, hints), drawn over transparent black while the right eye renders.
	vr::VROverlayHandle_t m_HudHandle = vr::k_ulOverlayHandleInvalid;

	// Above the menu after a game update (Game::CheckGameVersion), for some seconds of menu time.
	vr::VROverlayHandle_t m_NoticeHandle = vr::k_ulOverlayHandleInvalid;
	float m_NoticeSeconds = 0; // shown so long
	float m_NoticeAboveMenu = 0; // meters from the menu's center to the notice's
	std::chrono::steady_clock::time_point m_NoticeLast;
	bool m_NoticeDone = false;
	SharedTextureHolder m_HudTarget; // as large as the game's render target
	SharedTextureHolder m_HudCopy; // the HUD's part of it, which the HUD overlay shows
	struct ID3D11RenderTargetView *m_HudTargetView = nullptr;
	struct ID3D11RenderTargetView *m_HudSavedView = nullptr; // the game's, during the HUD's paint
	struct ID3D11DepthStencilView *m_HudSavedDepth = nullptr;
	int m_HudRect[4] = {}; // x, y, width, height in the render target
	bool m_RenderedHud = false;

	bool m_IsInitialized = false;
	bool m_ShutDown = false; // the game is quitting, the VR connection has ended
	bool m_RenderedNewFrame = false;
	bool m_CreatedVRTextures = false;

	bool m_PressedTurn = false;

	// One action set per combination of LeftHanded and WalkWithRightStick, each with all actions;
	// that one and base are active. Every binding in it counts, on either hand.
	static constexpr int kSetCount = 4; // index: LeftHanded + 2 * WalkWithRightStick
	vr::VRActionSetHandle_t m_ActionSets[kSetCount] = {};
	vr::VRActiveActionSet_t m_ActiveActionSet[2] = {}; // m_ActionSets[m_ActiveSet], base (laser, rumble)
	int m_ActiveSet = -1;

	// An action, once in each set.
	struct Action
	{
		vr::VRActionHandle_t handle[kSetCount] = { vr::k_ulInvalidActionHandle, vr::k_ulInvalidActionHandle,
		                                           vr::k_ulInvalidActionHandle, vr::k_ulInvalidActionHandle };
	};
	Action m_ActionPrimaryAttack;
	Action m_ActionSecondaryAttack;
	Action m_ActionJump;
	Action m_ActionCrouch;
	Action m_ActionUse;
	Action m_Pause;
	Action m_ActionWalk;
	Action m_ActionTurn;
	Action m_ActionResetPosition;
	Action m_MenuSelect;
	Action m_MenuBack;
	Action m_MenuUp;
	Action m_MenuDown;
	Action m_MenuLeft;
	Action m_MenuRight;
	vr::VRInputValueHandle_t m_InputHandLeft = vr::k_ulInvalidInputValueHandle;
	vr::VRInputValueHandle_t m_InputHandRight = vr::k_ulInvalidInputValueHandle;
	vr::VRActionHandle_t m_ActionPointerLeft;  // pose at /user/hand/left/pose/tip (menu laser)
	vr::VRActionHandle_t m_ActionPointerRight;
	// rumble: /actions/base/out/vibration_left/right, bound to the physical hands
	vr::VRActionHandle_t m_ActionVibrationLeft = vr::k_ulInvalidActionHandle;
	vr::VRActionHandle_t m_ActionVibrationRight = vr::k_ulInvalidActionHandle;
	// Tip pose relative to the controller pose, per hand (0 = right, 1 = left); learned while the
	// pointer action is active, because the action goes inactive once the overlay takes input.
	vr::HmdMatrix34_t m_PointerOffset[2] = {};
	bool m_HavePointerOffset[2] = { false, false };
	float m_TipSideOffset[2] = {}; // controller origin to the right of the tip, m (right, left)
	bool m_AimFromTip[2] = { false, false }; // hand pose is the tip pose (0 = right, 1 = left)

	TrackedDevicePoseData m_HmdPose;
	TrackedDevicePoseData m_LeftControllerPose;
	TrackedDevicePoseData m_RightControllerPose;

	QAngle m_RotationOffset = { 0, 0, 0 };
	std::chrono::steady_clock::time_point m_PrevFrameTime;
	bool m_InitialPosReset = false;
	int m_TrackingSpaceSettleFrames = 0; // until the poses are from the current tracking space

	float m_TurnSpeed = 0.15f;
	bool m_SnapTurning = true;
	float m_SnapTurnAngle = 30.0;
	bool m_LeftHanded = false;
	bool m_WalkWithRightStick = false;
	bool m_HeadOrientedWalking = false; // the stick walks where the head looks, not the hand
	float m_VRScale = 44.7f;
	float m_IpdScale = 1.0;
	bool m_6DOF = true;
	bool m_SeatedMode = false;
	// The player's body height (cm): Chell is as tall; seated, the eyes are where they'd be
	// standing, kEyeBelowCrown lower.
	float m_BodyHeight = 170.0f;
	static constexpr float kEyeBelowCrown = 11.0f; // cm, about the same for all adults
	// Not seated, Chell ducks when the eyes are lower than m_CrouchEyeHeight of their standing
	// height (from m_BodyHeight). See UpdateBodyCrouch.
	bool m_BodyCrouch = true;
	float m_CrouchEyeHeight = 0.75f;
	bool m_Roomscale = true;
	int m_AimMode = 1;
	bool m_Arms = true; // Chell's arms and hands are seen; they and the portal gun press buttons
	bool m_ApplyPitchAndRollPortalRotationOffset = true; // If `true`, the camera pitch/roll follows the exit portal's orientation when portalling
	float m_CameraUprightRecoveryTime = 0.25f; // If the above is `true`, the seconds until the camera is upright again after portalling, 0 = at once
	float m_VignetteWalking = 0.0f; // 0 = off, 1 = black
	float m_VignetteTurning = 0.8f; // 0 = off, 1 = black
	float m_VignetteAfterPortal = 1.0f; // 0 = off, 1 = black
	float m_VignetteClearAngle = 20.0f; // degrees from the center of the view that stay clear
	float m_HudDistance = 0.8f; // meters from the eyes to the HUD overlay
	bool m_ForceFeedback = true; // the controllers vibrate with the game's rumble
	float m_ForceFeedbackPortalGun = 0.5f; // scale of the portal gun hand's vibration, 0..1
	float m_HudPlacedDistance = 0; // the distance the HUD overlay is placed at

	bool m_CrouchButton = false; // the Crouch action is held
	bool m_CrouchedByBody = false; // the player crouches, see UpdateBodyCrouch
	bool m_DuckSent = false; // +duck is in effect
	// Game units the eyes are higher than the game puts them: it lowers them when Chell ducks
	// because the player crouches, whose eyes are lower already. Set by the hooks each frame.
	float m_EyeLift = 0;

	float m_SmoothTurnRate = 0; // degrees per second the stick turns right now, 0 with snap turning
	float m_VignetteMoving = 0; // current alpha from walking and turning, fades in and out
	float m_VignetteAlpha = 0; // shown right now, 0 = hidden
	float m_VignettePeak = 0; // highest alpha since it was shown
	float m_VignetteTanHalfWidth = 1; // of the overlay, seen from the head
	float m_VignetteDrawnAngle = -1; // the clear angle of its texture
	std::chrono::steady_clock::time_point m_VignetteTime;
	std::chrono::steady_clock::time_point m_VignetteShownAt;

	VR(Game *game);
	void initD3D11Callbacks();
	void InitOpenVR(); // VR_Init, done before the game creates its swap chain
	void UpdateMenuFormat();
	uint32_t m_MenuFormatHeight = 0; // MenuHeight() the menu overlay is set up for
	void CopyBackBuffer(struct IDXGISwapChain *swapChain);
	void PrepareWindowImage(struct IDXGISwapChain *swapChain);
	void CopyBackBufferToEye(SharedTextureHolder &eye);
	void GetWindowSize(int &width, int &height);
	void CreateBlankTexture();
	bool IsMenuVisible();
	void init();
	void Shutdown();
	int SetActionManifest(const char *fileName);
	void InstallApplicationManifest(const char *fileName);
	void Update();
	void CreateVRTextures();
	static bool RunningUnderWine();
	bool SubmitEyesUnderWine();
	void SubmitVRTextures();
	void RepositionOverlays();
	vr::HmdMatrix34_t MenuTransform(vr::ETrackingUniverseOrigin trackingOrigin, bool *poseValid = nullptr);
	void ShowStartupFrame(struct IDXGISwapChain *swapChain);
	void SubmitStartupFrame();
	void EndStartupFrames();
	void CreateAimDot();
	void ShowAimDot(const Vector &aim, const Vector &viewOrigin);
	void HideAimDot();
	void CreateVignette();
	void DrawVignette(float clearAngle);
	void UpdateVignette(float walkedDistance);
	void HideVignette();
	void CreateHudOverlay();
	void PlaceHudOverlay();
	void SetHudRect(int x, int y, int width, int height);
	bool BeginHudPaint(bool overHud = false);
	void EndHudPaint(bool overHud = false);
	void ShowHud();
	void HideHud();
	bool CreateNotice();
	void UpdateNotice(bool menuVisible);
	void GetPoses();
	void UpdatePosesAndActions();
	void GetViewParameters();
	void ProcessMenuInput();
	void ProcessInput();
	void UpdateBodyCrouch();
	void UpdateRumble(bool menuVisible);
	// A short pulse in the hand that pressed a button; the physical hand, not swapped for LeftHanded.
	void PulseButtonPress(bool rightHand);
	// The VR button for a hint of the game instructor, named by SteamVR, for a command of a lesson
	// ("+use"); nullptr if the mod doesn't send that command. The text stays valid.
	const char *HintButtonName(const char *binding);
	// The first button of the action in the active set that SteamVR names; nullptr if none.
	const char *ActionButtonName(const Action &action);
	void LogHintButtons(bool menuVisible);
	int m_HintButtonsLogged = -1; // set whose buttons are in the log
	int m_HintButtonsSet = -1;    // set LogHintButtons waits for since m_HintButtonsSince
	std::chrono::steady_clock::time_point m_HintButtonsSince;
	vr::HmdMatrix34_t GetControllerTipMatrix(vr::ETrackedControllerRole controllerRole);
	int GetPointerPose(vr::ETrackedControllerRole controllerRole, vr::HmdMatrix34_t &pose);
	bool CheckOverlayIntersectionForController(vr::VROverlayHandle_t overlayHandle, vr::ETrackedControllerRole controllerRole);
	Vector GetRightControllerAbsPos(Vector eyePosition = {0, 0, 0});
	Vector GetLeftControllerAbsPos(Vector eyePosition);
	Vector GetRecommendedViewmodelAbsPos(Vector eyePosition);
	// Where the gun would be in the hand: idle, with the default offsets.
	Vector GetHandGunAbsPos(Vector eyePosition);
	static void TurnByOffset(const QAngle &offset, Vector &forward, Vector &right, Vector &up);
	QAngle GetRecommendedViewmodelAbsAngle();
	void UpdateHMDAngles();
	void UpdateHeadTracking();
	void UpdateHeadPose();
	void UpdateHandTracking();
	Vector GetViewAngle();
	Vector GetViewOrigin(Vector setupOrigin);
	Vector GetViewOriginLeft(Vector setupOrigin);
	Vector GetViewOriginRight(Vector setupOrigin);
	bool CheckDigitalActionChanged(const Action &action, bool &state);
	bool GetAnalogActionData(const Action &action, vr::InputAnalogActionData_t &analogDataOut);
	vr::VRActionHandle_t ActiveHandle(const Action &action) const; // in the active set
	void UpdateActiveActionSet();
	float WalkYaw() const;
	void UpdateTrackingSpace();
	void ResetPosition();
	void MoveRoom(const Vector &step);
	void GetPoseData(vr::TrackedDevicePose_t &poseRaw, TrackedDevicePoseData &poseOut);
	void ParseConfigFile();
	void WaitForConfigUpdate();
	// Completes VR\config.txt from VR\config.default.txt.
	static void CompleteConfigFile();

	static constexpr float kMenuOverlayHeight = 1.8f; // meters
	// The menu's part of the back buffer and whether the menu shows, for the game window's mouse
	// (vr_input.cpp).
	static inline std::atomic<int> s_MenuPartWidth{0};
	static inline std::atomic<int> s_MenuPartHeight{0};
	static inline std::atomic<bool> s_MenuVisible{false};
};