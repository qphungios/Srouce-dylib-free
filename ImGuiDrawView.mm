//Require standard library
#import <Metal/Metal.h>
#import <MetalKit/MetalKit.h>
#import <Foundation/Foundation.h>
#include <iostream>
#include <UIKit/UIKit.h>
#include <vector>
#import "pthread.h"
#include <array>
#import <os/log.h>
#include <cmath>
#include <deque>
#include <fstream>
#include <algorithm>
#include <string>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <cinttypes>
#include <cerrno>
#include <cctype>
//Imgui library
#import "Esp/CaptainHook.h"
#import "Esp/ImGuiDrawView.h"
#import "IMGUI/imgui.h"
#import "IMGUI/imgui_internal.h"
#import "IMGUI/imgui_impl_metal.h"
#import "IMGUI/zzz.h"
#include "oxorany/oxorany_include.h"
#import "Helper/Mem.h"
#include "font.h"
//import "Hosts/NSObject+URL.h"
#import "Helper/Vector3.h"
#import "Helper/Vector2.h"
#import "Helper/Quaternion.h"
#import "Helper/Monostring.h"
#include "Helper/font.h"
#include "Helper/data.h"
ImFont *_espFont;
ImFont *verdana_smol;
ImFont *pixel_big;
ImFont *pixel_smol;
#include "Helper/Obfuscate.h"
#import "Helper/Hooks.h"
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#include <unistd.h>
#include <string.h>
#include "Other/dobby_defines.h"
#import "Other/H5hook.h"
#include "Other/Paste.h"

#include <sys/utsname.h>

NSString* getRealDeviceName() {
    struct utsname systemInfo;
    uname(&systemInfo);
    NSString *deviceCode = [NSString stringWithCString:systemInfo.machine encoding:NSUTF8StringEncoding];
    
    NSDictionary *deviceMap = @{
        @"iPhone10,3": @"iPhone X",
        @"iPhone10,6": @"iPhone X",
        @"iPhone11,2": @"iPhone XS",
        @"iPhone11,4": @"iPhone XS Max",
        @"iPhone11,6": @"iPhone XS Max",
        @"iPhone11,8": @"iPhone XR",
        @"iPhone12,1": @"iPhone 11",
        @"iPhone12,3": @"iPhone 11 Pro",
        @"iPhone12,5": @"iPhone 11 Pro Max",
        @"iPhone13,1": @"iPhone 12 mini",
        @"iPhone13,2": @"iPhone 12",
        @"iPhone13,3": @"iPhone 12 Pro",
        @"iPhone13,4": @"iPhone 12 Pro Max",
        @"iPhone14,2": @"iPhone 13 Pro",
        @"iPhone14,3": @"iPhone 13 Pro Max",
        @"iPhone14,4": @"iPhone 13 mini",
        @"iPhone14,5": @"iPhone 13",
        @"iPhone15,2": @"iPhone 14 Pro",
        @"iPhone15,3": @"iPhone 14 Pro Max",
        @"iPhone15,4": @"iPhone 14",
        @"iPhone15,5": @"iPhone 14 Plus",
        @"iPhone16,1": @"iPhone 15 Pro",
        @"iPhone16,2": @"iPhone 15 Pro Max",
        @"iPhone16,3": @"iPhone 15",
        @"iPhone16,4": @"iPhone 15 Plus",
        @"iPhone17,1": @"iPhone 16 Pro",
        @"iPhone17,2": @"iPhone 16 Pro Max",
        @"iPhone17,3": @"iPhone 16",
        @"iPhone17,4": @"iPhone 16 Plus",
        @"iPad13,18": @"iPad 10th Gen",
        @"iPad13,19": @"iPad 10th Gen",
        @"iPad14,1": @"iPad mini 7th Gen",
        @"iPad14,2": @"iPad mini 7th Gen",
        @"iPad14,3": @"iPad Air 11-inch M2",
        @"iPad14,4": @"iPad Air 13-inch M2",
        @"iPad16,1": @"iPad Pro 11-inch M4",
        @"iPad16,2": @"iPad Pro 11-inch M4",
        @"iPad16,3": @"iPad Pro 13-inch M4",
        @"iPad16,4": @"iPad Pro 13-inch M4",
    };
    
    NSString *realName = deviceMap[deviceCode];
    return realName ? realName : deviceCode;
}

#define Hook(x, y, z) \
{ \
    NSString* result_##y = StaticInlineHookPatch(("Frameworks/UnityFramework.framework/UnityFramework"), x, nullptr); \
    if (result_##y) { \
        void* result = StaticInlineHookFunction(("Frameworks/UnityFramework.framework/UnityFramework"), x, (void *) y); \
        *(void **) (&z) = (void*) result; \
    } \
}


#define kWidth  [UIScreen mainScreen].bounds.size.width
#define kHeight [UIScreen mainScreen].bounds.size.height
#define kScale [UIScreen mainScreen].scale

@interface ImGuiDrawView () <MTKViewDelegate>
@property (nonatomic, strong) id <MTLDevice> device;
@property (nonatomic, strong) id <MTLCommandQueue> commandQueue;
@property (nonatomic, strong) UIButton *speedx100ButtonView;
@property (nonatomic, strong) UISwitch *speedx100Switch;

@end


@implementation ImGuiDrawView
ImFont* verdanab;
ImFont* icons;
ImFont* interb;
ImFont* Urbanist;
static bool MenDeal = true;
static int currentLang = 1; // 0 = English, 1 = Tieng Viet
static float menuAlpha = 0.0f;
static float animProgress = 0.0f;
static float animSpeed = 3.0f;
static int frameCounter = 0;
static bool spin360 = false;
static float SpinSpeed = 5000.0f;
static bool isGameSDKInit = false;
static float watermarkScale = 0.75f;

- (void)saveSettings {
    NSUserDefaults *defaults = [NSUserDefaults standardUserDefaults];
    
    // Lưu các biến Vars (ESP)
    [defaults setBool:Vars.Enable forKey:@"Vars_Enable"];
    [defaults setBool:Vars.Box forKey:@"Vars_Box"];
    [defaults setBool:Vars.skeleton forKey:@"Vars_Skeleton"];
    [defaults setBool:Vars.lines forKey:@"Vars_Lines"];
    [defaults setBool:Vars.Health forKey:@"Vars_Health"];
    [defaults setBool:Vars.Outline forKey:@"Vars_Outline"];
    [defaults setBool:Vars.OOF forKey:@"Vars_OOF"];
    [defaults setBool:Vars.Name forKey:@"Vars_Name"];
    [defaults setBool:Vars.Distance forKey:@"Vars_Distance"];
    [defaults setBool:Vars.circlepos forKey:@"Vars_CirclePos"];
    [defaults setBool:Vars.enemycount forKey:@"Vars_EnemyCount"];
    
    // Lưu Aimbot
    [defaults setBool:Vars.Aimbot forKey:@"Vars_Aimbot"];
    [defaults setBool:Vars.VisibleCheck forKey:@"Vars_VisibleCheck"];
    [defaults setBool:Vars.IgnoreKnocked forKey:@"Vars_IgnoreKnocked"];
    
    // Lưu Combo/Slider
    [defaults setInteger:Vars.AimWhen forKey:@"Vars_AimWhen"];
    [defaults setInteger:Vars.AimHitbox forKey:@"Vars_AimHitbox"];
    [defaults setInteger:Vars.AimMode forKey:@"Vars_AimMode"];
    [defaults setFloat:Vars.AimFov forKey:@"Vars_AimFov"];
    [defaults setFloat:Vars.MenuAlpha forKey:@"Vars_MenuAlpha"];
    
    // Lưu ngôn ngữ
    [defaults setInteger:currentLang forKey:@"currentLang"];
    
    [defaults synchronize];
}

// Hàm tải cài đặt
- (void)loadSettings {
    NSUserDefaults *defaults = [NSUserDefaults standardUserDefaults];
    
    // Tải ESP
    Vars.Enable = [defaults boolForKey:@"Vars_Enable"];
    Vars.Box = [defaults boolForKey:@"Vars_Box"];
    Vars.skeleton = [defaults boolForKey:@"Vars_Skeleton"];
    Vars.lines = [defaults boolForKey:@"Vars_Lines"];
    Vars.Health = [defaults boolForKey:@"Vars_Health"];
    Vars.Outline = [defaults boolForKey:@"Vars_Outline"];
    Vars.OOF = [defaults boolForKey:@"Vars_OOF"];
    Vars.Name = [defaults boolForKey:@"Vars_Name"];
    Vars.Distance = [defaults boolForKey:@"Vars_Distance"];
    Vars.circlepos = [defaults boolForKey:@"Vars_CirclePos"];
    Vars.enemycount = [defaults boolForKey:@"Vars_EnemyCount"];
    
    // Tải Aimbot
    Vars.Aimbot = [defaults boolForKey:@"Vars_Aimbot"];
    Vars.VisibleCheck = [defaults boolForKey:@"Vars_VisibleCheck"];
    Vars.IgnoreKnocked = [defaults boolForKey:@"Vars_IgnoreKnocked"];
    
    // Tải Combo/Slider
    Vars.AimWhen = (int)[defaults integerForKey:@"Vars_AimWhen"];
    Vars.AimHitbox = (int)[defaults integerForKey:@"Vars_AimHitbox"];
    Vars.AimMode = (int)[defaults integerForKey:@"Vars_AimMode"];
    Vars.AimFov = [defaults floatForKey:@"Vars_AimFov"];
    Vars.MenuAlpha = [defaults floatForKey:@"Vars_MenuAlpha"] ?: 1.0f;
    
    // Tải ngôn ngữ
    currentLang = (int)[defaults integerForKey:@"currentLang"];
}
// ===== HẾT PHẦN HÀM =====

- (instancetype)initWithNibName:(nullable NSString *)nibNameOrNil bundle:(nullable NSBundle *)nibBundleOrNil
{
    self = [super initWithNibName:nibNameOrNil bundle:nibBundleOrNil];

    _device = MTLCreateSystemDefaultDevice();
    _commandQueue = [_device newCommandQueue];

    if (!self.device) abort();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    ImGui::StyleColorsClassic();
auto& Style = ImGui::GetStyle();

// --- Cấu trúc khung Menu ---
Style.WindowPadding     = ImVec2(12.0f, 12.0f);
Style.WindowTitleAlign  = ImVec2(0.5f, 0.5f);
Style.FramePadding      = ImVec2(8.0f, 8.0f);
Style.ScrollbarRounding = 12.0f;
Style.WindowRounding    = 18.0f;
Style.FrameRounding     = 9.0f;
Style.ChildRounding     = 14.0f;
Style.GrabRounding      = 8.0f;
Style.WindowBorderSize  = 0.0f;
Style.ChildBorderSize   = 1.0f;
Style.PopupBorderSize   = 1.0f;
Style.FrameBorderSize   = 0.8f;

// --- Bảng màu TRẮNG + TRONG SUỐT (KHÔNG MÀU SẮC) ---
ImVec4* colors = Style.Colors;

// Nền trắng trong suốt
colors[ImGuiCol_WindowBg]           = ImVec4(1.0f, 1.0f, 1.0f, 0.08f);
colors[ImGuiCol_ChildBg]            = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
colors[ImGuiCol_PopupBg]            = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);

// Viền trắng mờ
colors[ImGuiCol_Border]             = ImVec4(1.0f, 1.0f, 1.0f, 0.35f);

// CHỮ ĐEN
colors[ImGuiCol_Text]               = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
colors[ImGuiCol_TextDisabled]       = ImVec4(0.3f, 0.3f, 0.3f, 0.5f);

// Nền tiêu đề trắng trong suốt
colors[ImGuiCol_TitleBg]             = ImVec4(1.0f, 1.0f, 1.0f, 0.2f);
colors[ImGuiCol_TitleBgActive]       = ImVec4(1.0f, 1.0f, 1.0f, 0.3f);
colors[ImGuiCol_TitleBgCollapsed]    = ImVec4(1.0f, 1.0f, 1.0f, 0.1f);

// ===== TRẮNG =====
colors[ImGuiCol_CheckMark]           = ImVec4(0.0f, 0.0f, 0.0f, 0.8f);   // Checkmark đen
colors[ImGuiCol_SliderGrab]          = ImVec4(0.0f, 0.0f, 0.0f, 0.3f);   // Slider đen mờ
colors[ImGuiCol_SliderGrabActive]    = ImVec4(0.0f, 0.0f, 0.0f, 0.5f);
colors[ImGuiCol_ScrollbarBg]         = ImVec4(0, 0, 0, 0);
colors[ImGuiCol_ScrollbarGrab]       = ImVec4(0.2f, 0.2f, 0.2f, 0.15f);
colors[ImGuiCol_ScrollbarGrabHovered]= ImVec4(0.2f, 0.2f, 0.2f, 0.25f);
colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.2f, 0.2f, 0.2f, 0.4f);

colors[ImGuiCol_Button]              = ImVec4(1.0f, 1.0f, 1.0f, 0.05f);
colors[ImGuiCol_ButtonHovered]       = ImVec4(1.0f, 1.0f, 1.0f, 0.15f);
colors[ImGuiCol_ButtonActive]        = ImVec4(1.0f, 1.0f, 1.0f, 0.25f);

colors[ImGuiCol_Header]              = ImVec4(1.0f, 1.0f, 1.0f, 0.05f);
colors[ImGuiCol_HeaderHovered]       = ImVec4(1.0f, 1.0f, 1.0f, 0.12f);
colors[ImGuiCol_HeaderActive]        = ImVec4(1.0f, 1.0f, 1.0f, 0.2f);
colors[ImGuiCol_Tab]                 = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
colors[ImGuiCol_TabHovered]          = ImVec4(1.0f, 1.0f, 1.0f, 0.1f);
colors[ImGuiCol_TabActive]           = ImVec4(1.0f, 1.0f, 1.0f, 0.2f);

colors[ImGuiCol_FrameBg]             = ImVec4(1.0f, 1.0f, 1.0f, 0.03f);
colors[ImGuiCol_FrameBgHovered]      = ImVec4(1.0f, 1.0f, 1.0f, 0.08f);
colors[ImGuiCol_FrameBgActive]       = ImVec4(1.0f, 1.0f, 1.0f, 0.15f);

colors[ImGuiCol_ResizeGrip]          = ImVec4(0.2f, 0.2f, 0.2f, 0.1f);
colors[ImGuiCol_ResizeGripHovered]   = ImVec4(0.2f, 0.2f, 0.2f, 0.2f);
colors[ImGuiCol_ResizeGripActive]    = ImVec4(0.2f, 0.2f, 0.2f, 0.35f);
colors[ImGuiCol_NavHighlight]        = ImVec4(1.0f, 1.0f, 1.0f, 0.15f);

// --- Load Font ---
_espFont = io.Fonts->AddFontFromMemoryTTF(verdana, sizeof(verdana), 14.8f, NULL, io.Fonts->GetGlyphRangesVietnamese());
verdana_smol = io.Fonts->AddFontFromMemoryTTF(verdana, sizeof(verdana), 40, NULL, io.Fonts->GetGlyphRangesVietnamese());
pixel_big = io.Fonts->AddFontFromMemoryTTF((void*)smallestpixel, sizeof smallestpixel, 128, NULL, io.Fonts->GetGlyphRangesVietnamese());
pixel_smol = io.Fonts->AddFontFromMemoryTTF((void*)smallestpixel, sizeof smallestpixel, 10*2, NULL, io.Fonts->GetGlyphRangesVietnamese());

ImGui_ImplMetal_Init(_device);
    
    return self;
}

+ (void)showChange:(BOOL)open
{
    MenDeal = open;
}

- (MTKView *)mtkView
{
    return (MTKView *)self.view;
}

- (void)loadView
{
    CGFloat w = [UIApplication sharedApplication].windows[0].rootViewController.view.frame.size.width;
    CGFloat h = [UIApplication sharedApplication].windows[0].rootViewController.view.frame.size.height;
    self.view = [[MTKView alloc] initWithFrame:CGRectMake(0, 0, w, h)];
}


- (void)viewDidLoad {
    [super viewDidLoad];
    
    self.mtkView.device = self.device;
    self.mtkView.delegate = self;
    self.mtkView.clearColor = MTLClearColorMake(0, 0, 0, 0);
    self.mtkView.backgroundColor = [UIColor colorWithRed:0 green:0 blue:0 alpha:0];
    self.mtkView.clipsToBounds = YES;
}

#pragma mark - Interaction

- (void)updateIOWithTouchEvent:(UIEvent *)event
{
    UITouch *anyTouch = event.allTouches.anyObject;
    CGPoint touchLocation = [anyTouch locationInView:self.view];
    ImGuiIO &io = ImGui::GetIO();
    io.MousePos = ImVec2(touchLocation.x, touchLocation.y);

    BOOL hasActiveTouch = NO;
    for (UITouch *touch in event.allTouches)
    {
        if (touch.phase != UITouchPhaseEnded && touch.phase != UITouchPhaseCancelled)
        {
            hasActiveTouch = YES;
            break;
        }
    }
    io.MouseDown[0] = hasActiveTouch;
}

- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event
{
    [self updateIOWithTouchEvent:event];
}

- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event
{
    [self updateIOWithTouchEvent:event];
}

- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event
{
    [self updateIOWithTouchEvent:event];
}

- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event
{
    [self updateIOWithTouchEvent:event];
}

#pragma mark - MTKViewDelegate

- (void)drawInMTKView:(MTKView*)view
{
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize.x = view.bounds.size.width;
    io.DisplaySize.y = view.bounds.size.height;

    CGFloat framebufferScale = view.window.screen.nativeScale ?: UIScreen.mainScreen.nativeScale;
    io.DisplayFramebufferScale = ImVec2(framebufferScale, framebufferScale);
    io.DeltaTime = 1 / float(view.preferredFramesPerSecond ?: 120);
    
    id<MTLCommandBuffer> commandBuffer = [self.commandQueue commandBuffer];
    
    frameCounter++;
    if (frameCounter > 1000) frameCounter = 0;
        
    if (MenDeal == true) {
        [self.view setUserInteractionEnabled:YES];
    } else {
        [self.view setUserInteractionEnabled:NO];
    }

    MTLRenderPassDescriptor* renderPassDescriptor = view.currentRenderPassDescriptor;
    if (renderPassDescriptor != nil) {
        id <MTLRenderCommandEncoder> renderEncoder = [commandBuffer renderCommandEncoderWithDescriptor:renderPassDescriptor];
        [renderEncoder pushDebugGroup:@"ImGui Jane"];

        ImGui_ImplMetal_NewFrame(renderPassDescriptor);
        ImGui::NewFrame();

        // ===== 1. CODE VẼ MENU CHÍNH =====
        CGFloat x = (([UIApplication sharedApplication].windows[0].rootViewController.view.frame.size.width) - 400) / 2;
        CGFloat y = (([UIApplication sharedApplication].windows[0].rootViewController.view.frame.size.height) - 340) / 2;
        ImGui::SetNextWindowPos(ImVec2(x, y), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(360, 290), ImGuiCond_FirstUseEver);

        if (MenDeal) {
            if (animProgress < 1.0f) {
                animProgress += ImGui::GetIO().DeltaTime * animSpeed;
                if (animProgress > 1.0f) animProgress = 1.0f;
            }
        } else {
            if (animProgress > 0.0f) {
                animProgress -= ImGui::GetIO().DeltaTime * animSpeed;
                if (animProgress < 0.0f) animProgress = 0.0f;
            }
        }

        if (animProgress > 0.0f) {
            ImGui::GetStyle().Alpha = animProgress;
            
            float scale = 0.5f + 0.5f * animProgress;
            float baseWidth = 360.0f;
            float baseHeight = 290.0f;
            ImGui::SetNextWindowSize(ImVec2(baseWidth * scale, baseHeight * scale), ImGuiCond_Always);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowTitleAlign, ImVec2(0.5f, 0.5f));
                            
            ImGui::Begin(oxorany("telegram @qphungios - Zalo 0348609562"), &MenDeal, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

            ImGui::PushFont(_espFont);
            
            if (ImGui::BeginTabBar(oxorany("Tab"), ImGuiTabBarFlags_FittingPolicyScroll)) {
                
// --- Tab Main ---
if (ImGui::BeginTabItem("Main")) {
    ImGui::Spacing();
    
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(7.0f, 7.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 7.0f);

    // ===== CHIA 2 COT =====
    ImGui::Columns(2, nullptr, false);
    
    // ===== COT TRAI: ESP =====
    if (currentLang == 0) {

        // ===== English =====
        ImGui::Checkbox(oxorany("Enable Cheats"), &Vars.Enable);
        
        ImGui::Checkbox(oxorany("Line"), &Vars.lines);

        ImGui::Checkbox(oxorany("Box"), &Vars.Box);

        ImGui::Checkbox(oxorany("Skeleton"), &Vars.skeleton);

        ImGui::Checkbox(oxorany("Health"), &Vars.Health);

        ImGui::Checkbox(oxorany("Name"), &Vars.Name);

        ImGui::Checkbox(oxorany("Distance"), &Vars.Distance);

        ImGui::Checkbox(oxorany("Enemies Count"), &Vars.EnemyCount);

    } else {

        // ===== VIET NAM =====
        ImGui::Checkbox(oxorany("Bật Cheats"), &Vars.Enable);

        ImGui::Checkbox(oxorany("Đường Kẻ"), &Vars.lines);

        ImGui::Checkbox(oxorany("Hộp"), &Vars.Box);

        ImGui::Checkbox(oxorany("Xương"), &Vars.skeleton);

        ImGui::Checkbox(oxorany("Máu"), &Vars.Health);

        ImGui::Checkbox(oxorany("Tên"), &Vars.Name);

        ImGui::Checkbox(oxorany("Khoảng Cách"), &Vars.Distance);

        ImGui::Checkbox(oxorany("Số Kẻ Địch"), &Vars.EnemyCount);
    }
    
    ImGui::NextColumn();
    
    if (currentLang == 0) {

    ImGui::Checkbox("Enable Aimbot", &Vars.Aimbot);
    
    ImGui::Text("When To View");
    ImGui::Combo("##1", &Vars.AimWhen, Vars.dir, 4);
    
    ImGui::Text("Viewing Point");
    ImGui::Combo("##2", &Vars.AimHitbox, Vars.aimHitboxes, 3);
    
    ImGui::Text("When Shooting FOV");
    ImGui::Combo("##3", &Vars.AimMode, Vars.aimModes, 1);
    
    if (Vars.AimMode == 0) {
        ImGui::Text("Value FOV");
        ImGui::SliderFloat("##FOV", &Vars.AimFov, 0.0f, 360.0f, "%.0f");
    }
    
    ImGui::Checkbox("Visible Check", &Vars.VisibleCheck);
    ImGui::Checkbox("Ignore Knocked", &Vars.IgnoreKnocked);
    
} else {
    
    ImGui::Checkbox("Bật Aimbot", &Vars.Aimbot);
    
    ImGui::Text("Khi Nào Ngắm");
    ImGui::Combo("##1", &Vars.AimWhen, Vars.dir, 4);
    
    ImGui::Text("Vị Trí Ngắm");
    ImGui::Combo("##2", &Vars.AimHitbox, Vars.aimHitboxes, 3);
    
    ImGui::Text("Khi Bắn Góc");
    ImGui::Combo("##3", &Vars.AimMode, Vars.aimModes, 1);
    
    if (Vars.AimMode == 0) {
        ImGui::Text("Giá Trị Góc");
        ImGui::SliderFloat("##FOV", &Vars.AimFov, 0.0f, 500.0f, "%.0f");
    }
    
    ImGui::Checkbox("Ko Aim Sau Tường", &Vars.VisibleCheck);
    ImGui::Checkbox("Ko Gục Địch", &Vars.IgnoreKnocked); 

}
    
    ImGui::Columns(1);
    
    ImGui::PopStyleVar(2);
    ImGui::EndTabItem();
}

// --- Tab Misc ---
if (ImGui::BeginTabItem("Misc")) {
    ImGui::Spacing();

    // ===== TIÊU ĐỀ "CHỨC NĂNG ĐÃ BAN" MÀU XANH =====
if (currentLang == 0) {
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "Slider Float Cheats");
} else {
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "Mẹo Sử Dụng Phao Trượt");
}
    ImGui::Spacing();

    // ===== CHIA 2 CỘT =====
    ImGui::Columns(2, nullptr, false);

    // ============================================================
    // CỘT TRÁI
    // ============================================================

    // 3. Xoay Người Chơi
    if (currentLang == 0) {
        ImGui::Checkbox("Spin Player", &SpinBot390);
    } else {
        ImGui::Checkbox("Xoay Người Chơi", &SpinBot390);
    }

    // ============================================================
    // CỘT PHẢI
    // ============================================================
    ImGui::NextColumn();

    // 1. Kéo Địch (Pull Enemies)
    if (currentLang == 0) {
        if (ImGui::Checkbox("Button Pull Enemies", &Vars.ShowAiPlayer2Button)) {
            [[AiPlayer2Helper shared] updateUI];
        }
    } else {
        if (ImGui::Checkbox("Nút Kéo Địch", &Vars.ShowAiPlayer2Button)) {
            [[AiPlayer2Helper shared] updateUI];
        }
    }

    // 2. Dịch Chuyển 10M
    if (currentLang == 0) {
        if (ImGui::Checkbox("Button Teleport 10M", &Vars.ShowTele10MButton)) {
            [[Tele10MHelper shared] updateUI];
        }
    } else {
        if (ImGui::Checkbox("Nút dịch chuyển 10M", &Vars.ShowTele10MButton)) {
            [[Tele10MHelper shared] updateUI];
        }
    }

    ImGui::Columns(1);

    // ============================================================
    // XỬ LÝ SLIDER
    // ============================================================
    if (SpinBot390) {
        if (currentLang == 0) {
            ImGui::SliderFloat("Spin Speed", &Vars.AimSpeed, 1.0f, 1000.0f, "%.0f");
        } else {
            ImGui::SliderFloat("Tốc Độ Xoay", &Vars.AimSpeed, 1.0f, 1000.0f, "%.0f");
        }
    }

    ImGui::Separator();
    ImGui::Spacing();

    // ===== ESP LINE MODE COMBO (Ở DƯỚI CÙNG) =====
    if (currentLang == 0) {
    ImGui::Text("ESP Line Mode");
    const char* lineModes[] = { "Line Top", "Line Below" };
    ImGui::Combo("##LinePos", &Vars.LineMode, lineModes, 2);
    } else {
    ImGui::Text("ESP Đường Kẻ Dòng");
    const char* lineModesVN[] = {"Đường Kẻ Trên", "Đường Kẻ Dưới"};
    ImGui::Combo("##LinePos", &Vars.LineMode, lineModesVN, 2);
    }

    ImGui::EndTabItem();
}

// --- Tab Settings ---
if (ImGui::BeginTabItem("Settings")) {
    ImGui::Spacing();
    
    if (ImGui::Button("Kênh Thông Báo")) {
        [[UIApplication sharedApplication] openURL:[NSURL URLWithString:@"https://t.me/qphungioz"]];
    }
    if (ImGui::Button("Admin")) {
        [[UIApplication sharedApplication] openURL:[NSURL URLWithString:@"https://t.me/qphungios"]];
    }
    
    ImGui::Spacing();
    ImGui::Separator();

if (currentLang == 0) {

    if (ImGui::Button("Save Settings", ImVec2(80, 35))) {
        [self saveSettings];
    }
} else {
    if (ImGui::Button("Lưu Cài Đặt", ImVec2(80, 35))) {
        [self saveSettings];
    }
}
    ImGui::Spacing();
    ImGui::Separator();
    
if (currentLang == 0) {
    ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.6f, 1.0f), oxorany("Language"));;
} else {
    ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.6f, 1.0f), oxorany("Ngôn Ngữ"));;
}
    
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 0));
    
    if (ImGui::Button("English", ImVec2(80, 35))) {
        currentLang = 0;
        [self saveSettings];
    }
    ImGui::SameLine();
    if (ImGui::Button("Vietnamese", ImVec2(80, 35))) {
        currentLang = 1;
        [self saveSettings];
    }
    
    ImGui::PopStyleVar();
    
    ImGui::Spacing();

    if (currentLang == 0) {
        ImGui::TextDisabled("Selected: English");
    } else {
        ImGui::TextDisabled("make by @qphungios");
    }

    ImGui::EndTabItem();
}

// --- Tab INFO ---
if (ImGui::BeginTabItem("Account")) {
    ImGui::Spacing();

if (currentLang == 0) {
    ImGui::Text("This subscription is ");
    ImGui::SameLine(0, 0);
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "pro");
    ImGui::SameLine(0, 0);
    ImGui::Text(" and expires on ");
} else {
    ImGui::Text("make by ");
    ImGui::SameLine(0, 0);
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), " @qphungios");
    ImGui::SameLine(0, 0);
    ImGui::Text(" Zalo 0348609562");
}

ImGui::Spacing();

if (currentLang == 0) {
    ImGui::Text("");
    ImGui::SameLine(0, 0);
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "");
    ImGui::SameLine(0, 0);  
    ImGui::Text("");
        
    ImGui::Text("");
    ImGui::SameLine(0, 0);
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "");
} else {
    ImGui::Text("");
    ImGui::SameLine(0, 0);
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "");
    ImGui::SameLine(0, 0);
    ImGui::Text("");
        
    ImGui::Text("");
    ImGui::SameLine(0, 0);
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "");
}
        
ImGui::Spacing();
        
if (currentLang == 0) {
    ImGui::Text("Online patch status ");
    ImGui::SameLine(0, 0);
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "SDK 1.0.2 p000 - 0 version");
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "online runtime updates from server.");
} else {
    ImGui::Text("Trạng thái patch online ");
    ImGui::SameLine(0, 0);
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "SDK 1.0.2 p000 - 0 bản");
    ImGui::TextColored(ImVec4(0.29f, 0.56f, 0.85f, 1.0f), "cập nhật runtime online từ máy chủ.");
}

    ImGui::EndTabItem();
}
                ImGui::EndTabBar();
            }


            ImGui::PopFont();

            ImGui::End();
            ImGui::PopStyleVar();
        }

// --- CÁC HÀM LOGIC NGOÀI MENU ---
        if (!isGameSDKInit) {
            game_sdk->init();
            isGameSDKInit = true;
        }

        {
            get_players();

            draw_watermark();

            aimbot();

            Vars.isAimFov = (Vars.AimFov > 0);
        }

        ImGui::Render();
        ImDrawData* draw_data = ImGui::GetDrawData();
        ImGui_ImplMetal_RenderDrawData(draw_data, commandBuffer, renderEncoder);
        
        [renderEncoder popDebugGroup];
        [renderEncoder endEncoding];
        [commandBuffer presentDrawable:view.currentDrawable];
    }

    [commandBuffer commit];
}

- (void)mtkView:(nonnull MTKView *)view drawableSizeWillChange:(CGSize)size 
{
    // Nội dung để trống
}

@end