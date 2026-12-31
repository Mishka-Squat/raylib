/**********************************************************************************************
 *
 *   rcore_ios - Functions to manage window, graphics device and touch inputs
 *
 *   PLATFORM: IOS
 *       - iOS (arm64)
 *
 *   LIMITATIONS:
 *       - No keyboard input support
 *       - No gamepad input support
 *
 *   POSSIBLE IMPROVEMENTS:
 *       (none currently identified)
 *
 *   ADDITIONAL NOTES:
 *       - TRACELOG() function is located in raylib [utils] module
 *       - Taken from https://github.com/ghera/raylib-iOS (b0273b00), based on raylib PR #3880 by blueloveTH.
 *         Changed for this fork: input states are KeyState, touch points keep their order while they are down,
 *         the screen is in pixels without FLAG_WINDOW_HIGHDPI, gestures are updated by EndDrawing(), IsWindowResized() works, rlgl and default font are only
 *         initialized by InitWindow()
 *
 *   CONFIGURATION:
 *       #define RCORE_PLATFORM_CUSTOM_FLAG
 *           Custom flag for rcore on target platform -not used-
 *
 *   DEPENDENCIES:
 *       - ANGLE for iOS
 *       - gestures: Gestures system for touch-ready devices (or simulated from mouse inputs)
 *
 *
 *   LICENSE: zlib/libpng
 *
 *   Copyright (c) 2013-2024 Ramon Santamaria (@raysan5) and contributors
 *
 *   This software is provided "as-is", without any express or implied warranty. In no event
 *   will the authors be held liable for any damages arising from the use of this software.
 *
 *   Permission is granted to anyone to use this software for any purpose, including commercial
 *   applications, and to alter it and redistribute it freely, subject to the following restrictions:
 *
 *     1. The origin of this software must not be misrepresented; you must not claim that you
 *     wrote the original software. If you use this software in a product, an acknowledgment
 *     in the product documentation would be appreciated but is not required.
 *
 *     2. Altered source versions must be plainly marked as such, and must not be misrepresented
 *     as being the original software.
 *
 *     3. This notice may not be removed or altered from any source distribution.
 *
 **********************************************************************************************/

#include "libEGL/libEGL.h"

// iOS only supports callbacks
// We are not able to give users full control of the game loop
extern void ios_ready(void);            // Window can be initialized
extern void ios_update(bool resized);   // Update and draw one frame
extern void ios_destroy(void);          // Application is about to be terminated

#import <UIKit/UIKit.h>

// MARK: - GameViewController interface

@interface GameViewController : UIViewController
- (void)update;
@end

// MARK: - AppDelegate interface

@interface AppDelegate : UIResponder <UIApplicationDelegate>
@end

// MARK: - SceneDelegate interface

@interface SceneDelegate : UIResponder <UIWindowSceneDelegate>
@property(strong, nonatomic) UIWindow* window;
@end

// MARK: -

//----------------------------------------------------------------------------------
// Types and Structures Definition
//----------------------------------------------------------------------------------
typedef struct {
    GameViewController* viewController;  // Root view controller

    // Display data
    EGLDisplay device;   // Native display device (physical screen connection)
    EGLSurface surface;  // Surface to draw on, framebuffers (connected to context)
    EGLContext context;  // Graphic context, mode in which drawing can be done
    EGLConfig config;    // Graphic config

    // Touch points that are down, in the order they were pressed
    UITouch* touches[MAX_TOUCH_POINTS];
    int touchIds[MAX_TOUCH_POINTS];
    int touchCount;
    int touchLastId;
} PlatformData;

//----------------------------------------------------------------------------------
// Global Variables Definition
//----------------------------------------------------------------------------------
extern CoreData CORE;  // Global CORE state context

static PlatformData platform = {0};  // Platform specific data

//----------------------------------------------------------------------------------
// Module Internal Functions Declaration
//----------------------------------------------------------------------------------
int InitPlatform(void);     // Initialize platform (graphics, inputs and more)
void ClosePlatform(void);   // Close platform

// Check if application should close
bool WindowShouldClose(void) {
    if (CORE.Window.ready)
        return CORE.Window.shouldClose;
    else
        return true;
}

// Toggle fullscreen mode
void ToggleFullscreen(void) {
    TRACELOG(LOG_WARNING, "ToggleFullscreen() not available on target platform");
}

// Toggle borderless windowed mode
void ToggleBorderlessWindowed(void) {
    TRACELOG(LOG_WARNING, "ToggleBorderlessWindowed() not available on target platform");
}

// Set window state: maximized, if resizable
void MaximizeWindow(void) {
    TRACELOG(LOG_WARNING, "MaximizeWindow() not available on target platform");
}

// Set window state: minimized
void MinimizeWindow(void) {
    TRACELOG(LOG_WARNING, "MinimizeWindow() not available on target platform");
}

// Set window state: not minimized/maximized
void RestoreWindow(void) {
    TRACELOG(LOG_WARNING, "RestoreWindow() not available on target platform");
}

// Set window configuration state using flags
void SetWindowState(unsigned int flags) {
    TRACELOG(LOG_WARNING, "SetWindowState() not available on target platform");
}

// Clear window configuration state flags
void ClearWindowState(unsigned int flags) {
    TRACELOG(LOG_WARNING, "ClearWindowState() not available on target platform");
}

// Set icon for window
void SetWindowIcon(Image image) {
    TRACELOG(LOG_WARNING, "SetWindowIcon() not available on target platform");
}

// Set icon for window
void SetWindowIcons(Image* images, int count) {
    TRACELOG(LOG_WARNING, "SetWindowIcons() not available on target platform");
}

// Set title for window
void SetWindowTitle(const char* title) {
    CORE.Window.title = title;
}

// Set window position on screen (windowed mode)
void SetWindowPosition(int x, int y) {
    TRACELOG(LOG_WARNING, "SetWindowPosition() not available on target platform");
}

// Set monitor for the current window
void SetWindowMonitor(int monitor) {
    TRACELOG(LOG_WARNING, "SetWindowMonitor() not available on target platform");
}

// Set window minimum dimensions (FLAG_WINDOW_RESIZABLE)
void SetWindowMinSize(int width, int height) {
    CORE.Window.screenMin.width = width;
    CORE.Window.screenMin.height = height;
}

// Set window maximum dimensions (FLAG_WINDOW_RESIZABLE)
void SetWindowMaxSize(int width, int height) {
    CORE.Window.screenMax.width = width;
    CORE.Window.screenMax.height = height;
}

// Set window dimensions
void SetWindowSize(int width, int height) {
    TRACELOG(LOG_WARNING, "SetWindowSize() not available on target platform");
}

// Set window opacity, value opacity is between 0.0 and 1.0
void SetWindowOpacity(float opacity) {
    TRACELOG(LOG_WARNING, "SetWindowOpacity() not available on target platform");
}

// Set window focused
void SetWindowFocused(void) {
    TRACELOG(LOG_WARNING, "SetWindowFocused() not available on target platform");
}

// Get native window handle
void* GetWindowHandle(void) {
    TRACELOG(LOG_WARNING, "GetWindowHandle() not implemented on target platform");
    return NULL;
}

// Get number of monitors
int GetMonitorCount(void) {
    return 1;
}

// Get current monitor id
int GetCurrentMonitor(void) {
    return 0;
}

// Get selected monitor position
Vector2 GetMonitorPosition(int monitor) {
    return (Vector2){0, 0};
}

// Get selected monitor width (currently used by monitor)
int GetMonitorWidth(int monitor) {
    return CORE.Window.screen.width;
}

// Get selected monitor height (currently used by monitor)
int GetMonitorHeight(int monitor) {
    return CORE.Window.screen.height;
}

// Get selected monitor physical width in millimetres
int GetMonitorPhysicalWidth(int monitor) {
    TRACELOG(LOG_WARNING, "GetMonitorPhysicalWidth() not implemented on target platform");
    return 0;
}

// Get selected monitor physical height in millimetres
int GetMonitorPhysicalHeight(int monitor) {
    TRACELOG(LOG_WARNING, "GetMonitorPhysicalHeight() not implemented on target platform");
    return 0;
}

// Get selected monitor refresh rate
int GetMonitorRefreshRate(int monitor) {
    TRACELOG(LOG_WARNING, "GetMonitorRefreshRate() not implemented on target platform");
    return 0;
}

// Get the human-readable, UTF-8 encoded name of the selected monitor
const char* GetMonitorName(int monitor) {
    TRACELOG(LOG_WARNING, "GetMonitorName() not implemented on target platform");
    return "";
}

// Get window position XY on monitor
Vector2 GetWindowPosition(void) {
    TRACELOG(LOG_WARNING, "GetWindowPosition() not implemented on target platform");
    return (Vector2){0, 0};
}

// Get window scale DPI factor for current monitor
Vector2 GetWindowScaleDPI(void) {
    CGFloat scale = platform.viewController.view.window.windowScene.screen.nativeScale;
    return (Vector2){scale, scale};
}

// Get display scale DPI factor for current monitor
Vector2 GetDisplayScaleDPI(void) {
    return GetWindowScaleDPI();
}

// Set clipboard text content
void SetClipboardText(const char* text) {
    UIPasteboard* pasteboard = [UIPasteboard generalPasteboard];
    pasteboard.string = [NSString stringWithUTF8String:text];
}

// Get clipboard text content
const char* GetClipboardText(void) {
    UIPasteboard* pasteboard = [UIPasteboard generalPasteboard];
    NSString* clipboard = pasteboard.string;
    return clipboard.UTF8String;
}

// Set clipboard image content
bool SetClipboardImage(Image image) {
    TRACELOG(LOG_WARNING, "SetClipboardImage() not implemented on target platform");
    return false;
}

// Get clipboard image
Image GetClipboardImage(void) {
    Image image = { 0 };

    UIPasteboard* pasteboard = [UIPasteboard generalPasteboard];
    UIImage* clipboardImage = pasteboard.image;

    if (clipboardImage != nil) {
        // Convert UIImage to PNG data
        NSData* pngData = UIImagePNGRepresentation(clipboardImage);

        if (pngData != nil) {
            image = LoadImageFromMemory(".png", (const unsigned char*)[pngData bytes], (int)[pngData length]);

            if (IsImageValid(image)) {
                TRACELOG(LOG_INFO, "CLIPBOARD: Got image from clipboard successfully");
            }
        }
    }

    if (!IsImageValid(image)) {
        TRACELOG(LOG_WARNING, "CLIPBOARD: No valid image data in clipboard");
    }

    return image;
}

// Show mouse cursor
void ShowCursor(void) {
    CORE.Input.Mouse.cursorHidden = false;
}

// Hides mouse cursor
void HideCursor(void) {
    CORE.Input.Mouse.cursorHidden = true;
}

// Enables cursor (unlock cursor)
void EnableCursor(void) {
    // Set cursor position in the middle
    SetMousePosition(CORE.Window.screen.width / 2, CORE.Window.screen.height / 2);

    CORE.Input.Mouse.cursorHidden = false;
}

// Disables cursor (lock cursor)
void DisableCursor(void) {
    // Set cursor position in the middle
    SetMousePosition(CORE.Window.screen.width / 2, CORE.Window.screen.height / 2);

    CORE.Input.Mouse.cursorHidden = true;
}

// Swap back buffer with front buffer (screen drawing)
void SwapScreenBuffer(void) {
    if (platform.surface != EGL_NO_SURFACE) eglSwapBuffers(platform.device, platform.surface);
}

//----------------------------------------------------------------------------------
// Module Functions Definition: Misc
//----------------------------------------------------------------------------------

// Get elapsed time measure in seconds since InitTimer()
double GetTime(void) {
    double time = 0.0;
    struct timespec ts = {0};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    unsigned long long int nanoSeconds = (unsigned long long int)ts.tv_sec * 1000000000LLU + (unsigned long long int)ts.tv_nsec;

    time = (double)(nanoSeconds - CORE.Time.base) * 1e-9;  // Elapsed time since InitTimer()

    return time;
}

// Open URL with default system browser (if available)
// NOTE: This function is only safe to use if you control the URL given.
// A user could craft a malicious string performing another action.
// Only call this function yourself not with user input or make sure to check the string yourself.
// Ref: https://github.com/raysan5/raylib/issues/686
void OpenURL(const char* url) {
    NSURL* nsurl = [NSURL URLWithString:[NSString stringWithUTF8String:url]];
    [[UIApplication sharedApplication] openURL:nsurl options:@{} completionHandler:nil];
}

//----------------------------------------------------------------------------------
// Module Functions Definition: Inputs
//----------------------------------------------------------------------------------

// Set internal gamepad mappings
int SetGamepadMappings(const char* mappings) {
    TRACELOG(LOG_WARNING, "SetGamepadMappings() not implemented on target platform");
    return 0;
}

// Set gamepad vibration
void SetGamepadVibration(int gamepad, float leftMotor, float rightMotor, float duration) {
    TRACELOG(LOG_WARNING, "GamepadSetVibration() not implemented on target platform");
}

// Set mouse position XY
void SetMousePosition(int x, int y) {
    CORE.Input.Mouse.currentPosition = (Vector2){(float)x, (float)y};
    CORE.Input.Mouse.previousPosition = CORE.Input.Mouse.currentPosition;
}

// Set mouse cursor
void SetMouseCursor(int cursor) {
    TRACELOG(LOG_WARNING, "SetMouseCursor() not implemented on target platform");
}

// Get physical key name.
const char *GetKeyName(int key) {
    TRACELOG(LOG_WARNING, "GetKeyName() not implemented on target platform");
    return "";
}

// Register all input events
// NOTE: UIKit calls the touch callbacks between two frames, here the current state only becomes the previous one,
// gestures are updated by EndDrawing()
void PollInputEvents(void) {
    // Reset keys/chars pressed registered
    CORE.Input.Keyboard.keyPressedQueueCount = 0;
    CORE.Input.Keyboard.charPressedQueueCount = 0;

    // Reset last gamepad button/axis registered state
    CORE.Input.Gamepad.lastButtonPressed = 0;  // GAMEPAD_BUTTON_UNKNOWN

    // Register previous keys states
    for (int i = 0; i < MAX_KEYBOARD_KEYS; i++) {
        CORE.Input.Keyboard.previousKeyState[i] = CORE.Input.Keyboard.currentKeyState[i];
        CORE.Input.Keyboard.keyRepeatInFrame[i] = 0;
    }

    // Register previous mouse states
    for (int i = 0; i < MAX_MOUSE_BUTTONS; i++) CORE.Input.Mouse.previousButtonState[i] = CORE.Input.Mouse.currentButtonState[i];
    CORE.Input.Mouse.previousPosition = CORE.Input.Mouse.currentPosition;

    // Register previous touch states and positions
    // NOTE: Current touch positions are not reset: touch[0] is the mouse, it stays where the finger left it
    for (int i = 0; i < MAX_TOUCH_POINTS; i++) {
        CORE.Input.Touch.previousTouchState[i] = CORE.Input.Touch.currentTouchState[i];
        CORE.Input.Touch.previousPosition[i] = CORE.Input.Touch.currentPosition[i];
    }

    CORE.Window.resizedLastFrame = false;
}

//----------------------------------------------------------------------------------
// Module Internal Functions Definition
//----------------------------------------------------------------------------------

// Get screen units per view point
// NOTE: UIKit measures in points. The screen is in pixels, like on Android,
// and only with FLAG_WINDOW_HIGHDPI in points
static float GetScreenPointScale(void) {
    return FLAG_IS_SET(CORE.Window.flags, FLAG_WINDOW_HIGHDPI) ? 1.0f : GetWindowScaleDPI().x;
}

// Setup window sizes from the size of the view, in points
static void SetupWindowSizes(int width, int height) {
    float density = GetWindowScaleDPI().x;
    float unit = GetScreenPointScale();
    CORE.Window.screen.width = (int)roundf(width * unit);
    CORE.Window.screen.height = (int)roundf(height * unit);
    CORE.Window.display.width = (int)roundf(width * density);
    CORE.Window.display.height = (int)roundf(height * density);
    CORE.Window.render.width = CORE.Window.display.width;
    CORE.Window.render.height = CORE.Window.display.height;
    CORE.Window.currentFbo.width = CORE.Window.display.width;
    CORE.Window.currentFbo.height = CORE.Window.display.height;
    CORE.Window.screenScale = MatrixScale(density / unit, density / unit, 1.0f);
}

// Initialize platform: graphics, inputs and more
int InitPlatform(void) {
    CORE.Window.flags |= FLAG_FULLSCREEN_MODE;

    EGLint samples = 0;
    EGLint sampleBuffer = 0;
    if (CORE.Window.flags & FLAG_MSAA_4X_HINT) {
        samples = 4;
        sampleBuffer = 1;
        TRACELOG(LOG_INFO, "DISPLAY: Trying to enable MSAA x4");
    }

    const EGLint framebufferAttribs[] = {
        EGL_RENDERABLE_TYPE, (rlGetVersion() == RL_OPENGL_ES_30) ? EGL_OPENGL_ES3_BIT : EGL_OPENGL_ES2_BIT,  // Type of context support
        EGL_RED_SIZE, 8,                                                                                     // RED color bit depth (alternative: 5)
        EGL_GREEN_SIZE, 8,                                                                                   // GREEN color bit depth (alternative: 6)
        EGL_BLUE_SIZE, 8,                                                                                    // BLUE color bit depth (alternative: 5)
        // EGL_TRANSPARENT_TYPE, EGL_NONE, // Request transparent framebuffer (EGL_TRANSPARENT_RGB does not work on RPI)
        EGL_DEPTH_SIZE, 16,  // Depth buffer size (Required to use Depth testing!)
        // EGL_STENCIL_SIZE, 8,      // Stencil buffer size
        EGL_SAMPLE_BUFFERS, sampleBuffer,  // Activate MSAA
        EGL_SAMPLES, samples,              // 4x Antialiasing if activated (Free on MALI GPUs)
        EGL_NONE};

    const EGLint contextAttribs[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_NONE};

    EGLint numConfigs = 0;

    // Get an EGL device connection
    platform.device = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (platform.device == EGL_NO_DISPLAY) {
        TRACELOG(LOG_WARNING, "DISPLAY: Failed to initialize EGL device");
        return -1;
    }

    // Initialize the EGL device connection
    if (eglInitialize(platform.device, NULL, NULL) == EGL_FALSE) {
        // If all of the calls to eglInitialize returned EGL_FALSE then an error has occurred.
        TRACELOG(LOG_WARNING, "DISPLAY: Failed to initialize EGL device");
        return -1;
    }

    // Get an appropriate EGL framebuffer configuration
    eglChooseConfig(platform.device, framebufferAttribs, &platform.config, 1, &numConfigs);

    // Set rendering API
    eglBindAPI(EGL_OPENGL_ES_API);

    // Create an EGL rendering context
    platform.context = eglCreateContext(platform.device, platform.config, EGL_NO_CONTEXT, contextAttribs);
    if (platform.context == EGL_NO_CONTEXT) {
        TRACELOG(LOG_WARNING, "DISPLAY: Failed to create EGL context");
        return -1;
    }

    // Create an EGL window surface
    EGLint displayFormat = 0;

    // EGL_NATIVE_VISUAL_ID is an attribute of the EGLConfig that is guaranteed to be accepted by ANativeWindow_setBuffersGeometry()
    // As soon as we picked a EGLConfig, we can safely reconfigure the ANativeWindow buffers to match, using EGL_NATIVE_VISUAL_ID
    eglGetConfigAttrib(platform.device, platform.config, EGL_NATIVE_VISUAL_ID, &displayFormat);

    // eglCreateWindowSurface(platform.device, platform.config, platform.app->window, NULL);
    // bridged cast rootViewController.view.layer; to void*
    // Layer pixel density, same source as the render size computed by GetWindowScaleDPI()
    platform.viewController.view.contentScaleFactor = GetWindowScaleDPI().x;
    void* native_window = (__bridge void*)platform.viewController.view.layer;
    platform.surface = eglCreateWindowSurface(platform.device, platform.config, native_window, NULL);

    // There must be at least one frame displayed before the buffers are swapped
    // eglSwapInterval(platform.device, 1);

    if (eglMakeCurrent(platform.device, platform.surface, platform.surface, platform.context) == EGL_FALSE) {
        TRACELOG(LOG_WARNING, "DISPLAY: Failed to attach EGL rendering context to EGL surface");
        return -1;
    } else {
        // View size, not screen size: still correct if the scene is smaller than the screen
        CGSize screenSize = platform.viewController.view.bounds.size;
        SetupWindowSizes(screenSize.width, screenSize.height);

        TRACELOG(LOG_INFO, "DISPLAY: Device initialized successfully");
        TRACELOG(LOG_INFO, "    > Display size: %i x %i", CORE.Window.display.width, CORE.Window.display.height);
        TRACELOG(LOG_INFO, "    > Screen size:  %i x %i", CORE.Window.screen.width, CORE.Window.screen.height);
        TRACELOG(LOG_INFO, "    > Render size:  %i x %i", GetRenderWidth(), GetRenderHeight());
        TRACELOG(LOG_INFO, "    > Viewport offsets: %i, %i", CORE.Window.renderOffset.x, CORE.Window.renderOffset.y);
        TRACELOG(LOG_INFO, "    > EGL: %s", eglQueryString(platform.device, EGL_VERSION));
    }

    //----------------------------------------------------------------------------
    // Load OpenGL extensions
    // NOTE: GL procedures address loader is required to load extensions
    rlLoadExtensions(eglGetProcAddress);

    CORE.Window.ready = true;

    // NOTE: rlgl, the default viewport and the default font are initialized by InitWindow()

    InitTimer();
    CORE.Storage.basePath = GetWorkingDirectory();
    TRACELOG(LOG_INFO, "PLATFORM: IOS: Initialized successfully");
    return 0;
}

// Close platform
void ClosePlatform(void) {
    // NOTE: raylib-level cleanup (rlglClose, UnloadFontDefault) is done in CloseWindow()
    // before calling ClosePlatform(). Here we only tear down EGL resources.

    // Close surface, context and display
    if (platform.device != EGL_NO_DISPLAY) {
        eglMakeCurrent(platform.device, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);

        if (platform.surface != EGL_NO_SURFACE) {
            eglDestroySurface(platform.device, platform.surface);
            platform.surface = EGL_NO_SURFACE;
        }

        if (platform.context != EGL_NO_CONTEXT) {
            eglDestroyContext(platform.device, platform.context);
            platform.context = EGL_NO_CONTEXT;
        }

        eglTerminate(platform.device);
        platform.device = EGL_NO_DISPLAY;
    }
}

static void RecreatePlatformSurface(void* layer, int width, int height, bool isInteractivelyResizing) {
    // A transition can report a zero-sized view: SetupWindowSizes(0, 0) would zero the render size
    if ((width <= 0) || (height <= 0)) return;

    UIView* view = platform.viewController.view;

    // Ours to size on iOS 26 and later, where a scene resizes without the system resizing its window;
    // below that UIKit owns the frame and animates it through a rotation. The view's placement and the
    // safe area both live in this space: a stale window pins the content to its own corner and keeps the
    // launch insets, which is how the bottom row ends up past the render pass.
    if (@available(iOS 26.0, *)) view.window.frame = CGRectMake(0, 0, width, height);

    if (isInteractivelyResizing) {
        // Stretch the presentation instead of recreating the surface
        float unit = GetScreenPointScale();
        CGSize canvas = CGSizeMake(CORE.Window.screen.width / unit, CORE.Window.screen.height / unit);
        if ((canvas.width > 0) && (canvas.height > 0)) {
            view.transform = CGAffineTransformMakeScale(width/canvas.width, height/canvas.height);
            view.bounds = CGRectMake(0, 0, canvas.width, canvas.height);
            view.center = CGPointMake(width/2.0, height/2.0);
        }

        return;
    }

    view.transform = CGAffineTransformIdentity;
    view.frame = CGRectMake(0, 0, width, height);

    // The display's scale is a trait, not a constant: it belongs to whichever screen the
    // scene is on (a different panel after a fold, an external display) and can differ
    // from the one this view was created with in InitPlatform. The layer's drawable
    // follows contentScaleFactor, so it is refreshed together with the bounds -- else the
    // surface is rendered at the old density (blurry, and misplaced once the size differs).
    CGFloat scale = GetWindowScaleDPI().x;
    if (scale > 0.0) view.contentScaleFactor = scale;

    if (platform.surface != EGL_NO_SURFACE) {
        eglDestroySurface(platform.device, platform.surface);
    }

    platform.surface = eglCreateWindowSurface(platform.device, platform.config, layer, NULL);
    if (platform.surface == EGL_NO_SURFACE) {
        TRACELOG(LOG_WARNING, "DISPLAY: Failed to recreate EGL surface (%d x %d)", width, height);
        return;
    }

    eglMakeCurrent(platform.device, platform.surface, platform.surface, platform.context);

    SetupWindowSizes(width, height);
    CORE.Window.resizedLastFrame = true;  // Reset by PollInputEvents(), at the end of the frame drawn below

    SetupViewport(CORE.Window.currentFbo.width, CORE.Window.currentFbo.height);

    TRACELOG(LOG_INFO, "SIZE CHANGED: Surface recreated. New size: %d x %d", width, height);

    ios_update(true);
}

// MARK: - GameViewController implementation

@implementation GameViewController

- (void)viewDidLoad {
    [super viewDidLoad];
    // self.modalPresentationCapturesStatusBarAppearance = true;
    platform.viewController = self;
    self.view.multipleTouchEnabled = true;
    [self setNeedsUpdateOfScreenEdgesDeferringSystemGestures];
}

- (void)viewWillTransitionToSize:(CGSize)size withTransitionCoordinator:(id<UIViewControllerTransitionCoordinator>)coordinator {
    [super viewWillTransitionToSize:size withTransitionCoordinator:coordinator];
    // iOS 26 and later goes through the scene delegate, which also reports the interaction state
    if (@available(iOS 26.0, *)) return;

    [coordinator animateAlongsideTransition:^(id<UIViewControllerTransitionCoordinatorContext> context) {
        // No interaction state to read before iOS 26: the game is notified of every size change
        RecreatePlatformSurface((__bridge void*)self.view.layer, (int)size.width, (int)size.height, false);
    } completion:nil];
}

- (bool)prefersStatusBarHidden {
    return true;
}

- (UIRectEdge)preferredScreenEdgesDeferringSystemGestures {
    // Defer only side-edge system gestures so touches near left/right borders are prioritized.
    return (UIRectEdgeLeft | UIRectEdgeRight);
}

- (void)update {
    if (IsWindowFocused())
        ios_update(false);
}

- (BOOL)gestureRecognizerShouldBegin:(UIGestureRecognizer*)gestureRecognizer {
    // In iOS 17, Messages allows you to interactively resize iMessage apps with a vertical pan gesture. Messages handles any conflicts between resize gestures and your custom gestures. If your app uses manual touch handling, override those methods in your app’s UIView. You can either change your manual touch handling code to use a gesture recognizer instead, or your UIView can override gestureRecognizerShouldBegin: and return NO when your iMessage app doesn’t own the gesture.
    return false;
}

// Update positions of the touch points that are down
static void UpdateTouchPositions(void) {
    float unit = GetScreenPointScale();

    for (int i = 0; i < platform.touchCount; i++) {
        CGPoint location = [platform.touches[i] locationInView:platform.viewController.view];
        CORE.Input.Touch.currentPosition[i] = (Vector2){location.x * unit, location.y * unit};
        CORE.Input.Touch.pointId[i] = platform.touchIds[i];
    }

    CORE.Input.Touch.pointCount = platform.touchCount;

    // Map touch[0] as mouse input for convenience
    // NOTE: Without touch points it is the position where the last one was released
    CORE.Input.Mouse.currentPosition = CORE.Input.Touch.currentPosition[0];
}

// Update states of the touch points
static void UpdateTouchStates(void) {
    for (int i = 0; i < MAX_TOUCH_POINTS; i++) {
        if (i >= CORE.Input.Touch.pointCount)
            INPUT_RELEASE_KEY(CORE.Input.Touch.currentTouchState[i]);  // ACTION: UP
        else if (!INPUT_IS_PRESSED(CORE.Input.Touch.currentTouchState[i]))
            INPUT_PRESS_KEY(CORE.Input.Touch.currentTouchState[i]);  // ACTION: DOWN
        else if (Vector2Distance(CORE.Input.Touch.currentPosition[i], CORE.Input.Touch.previousPosition[i]) > 3.0f)
            INPUT_SET_MOVED(CORE.Input.Touch.currentTouchState[i]);  // ACTION: MOVE
    }
}

static void ReleaseTouches(NSSet<UITouch*>* touches) {
    // The released touch points are at their last position before they are removed
    UpdateTouchPositions();

    for (UITouch* touch in touches) {
        int index = 0;
        while ((index < platform.touchCount) && (platform.touches[index] != touch)) index++;
        if (index == platform.touchCount) continue;  // There were already MAX_TOUCH_POINTS when it was pressed

        platform.touchCount--;
        for (int i = index; i < platform.touchCount; i++) {
            platform.touches[i] = platform.touches[i + 1];
            platform.touchIds[i] = platform.touchIds[i + 1];
        }
        platform.touches[platform.touchCount] = nil;
    }

    UpdateTouchPositions();
    UpdateTouchStates();
}

// touch callbacks
- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    bool firstTouch = (platform.touchCount == 0);

    for (UITouch* touch in touches) {
        if (platform.touchCount == MAX_TOUCH_POINTS) break;
        platform.touches[platform.touchCount] = touch;
        platform.touchIds[platform.touchCount] = ++platform.touchLastId;
        platform.touchCount++;
    }

    UpdateTouchPositions();
    UpdateTouchStates();

    // The mouse did not move from the last touch to this one
    if (firstTouch) CORE.Input.Mouse.previousPosition = CORE.Input.Mouse.currentPosition;
}

- (void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    UpdateTouchPositions();
    UpdateTouchStates();
}

- (void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    ReleaseTouches(touches);
}

- (void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    ReleaseTouches(touches);
}

@end

// MARK: - SceneDelegate implementation

@implementation SceneDelegate

- (void)windowScene:(UIWindowScene*)windowScene didUpdateEffectiveGeometry:(UIWindowSceneGeometry*)previousEffectiveGeometry API_AVAILABLE(ios(26.0)) {
    if (!CORE.Window.ready) return;

    CGSize size = windowScene.effectiveGeometry.coordinateSpace.bounds.size;
    RecreatePlatformSurface((__bridge void*)platform.viewController.view.layer, (int)size.width, (int)size.height, windowScene.effectiveGeometry.isInteractivelyResizing);
}

- (void)scene:(UIScene*)scene willConnectToSession:(UISceneSession*)session options:(UISceneConnectionOptions*)connectionOptions {
    // Single fullscreen window: ignore other roles (external display) so the system keeps mirroring
    if (![session.role isEqualToString:UIWindowSceneSessionRoleApplication]) return;

    self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*)scene];
    self.window.rootViewController = [[GameViewController alloc] init];
    [self.window makeKeyAndVisible];
    ios_ready();
    CADisplayLink* displayLink = [CADisplayLink displayLinkWithTarget:self.window.rootViewController selector:@selector(update)];
    [displayLink addToRunLoop:[NSRunLoop currentRunLoop] forMode:NSDefaultRunLoopMode];
}

- (void)sceneWillResignActive:(UIScene*)scene {
    // Use this method to pause ongoing tasks, disable timers, and invalidate graphics rendering callbacks.
    CORE.Window.flags |= FLAG_WINDOW_UNFOCUSED;

    // The display link is gated on this very flag, so no frame would ever see the app
    // leaving. Grant one here, while the surface is still alive: inside it
    // IsWindowFocused() is already false, which is where the game pauses and paints
    // what the OS snapshots (background, control centre, incoming call).
    if (CORE.Window.ready) ios_update(false);
}

- (void)sceneDidBecomeActive:(UIScene*)scene {
    CORE.Window.flags &= ~FLAG_WINDOW_UNFOCUSED;
}

@end

// MARK: - AppDelegate implementation

@implementation AppDelegate

// Scene configuration, since the app declares no UIApplicationSceneManifest in Info.plist
- (UISceneConfiguration*)application:(UIApplication*)application configurationForConnectingSceneSession:(UISceneSession*)connectingSceneSession options:(UISceneConnectionOptions*)options {
    UISceneConfiguration* configuration = [UISceneConfiguration configurationWithName:@"Default Configuration" sessionRole:connectingSceneSession.role];
    configuration.sceneClass = [UIWindowScene class];
    configuration.delegateClass = [SceneDelegate class];
    return configuration;
}

- (void)applicationWillTerminate:(UIApplication*)application {
    ios_destroy();

    if (platform.device != EGL_NO_DISPLAY) {
        // the user does not call CloseWindow() before exiting
        TRACELOG(LOG_ERROR, "DISPLAY: CloseWindow() should be called before terminating the application");
    }
    // If 'platform.device' is already set to 'EGL_NO_DISPLAY'
    // this means that the user has already called 'CloseWindow()'
}

@end

/* main() */
int main(int argc, char* argv[]) {
    return UIApplicationMain(argc, argv, nil, NSStringFromClass([AppDelegate class]));
}

// EOF
