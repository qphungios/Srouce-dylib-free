#import <mach-o/dyld.h>
#import <dlfcn.h>
#import <sys/sysctl.h>
#import <UIKit/UIKit.h>

#import "vinhtran.hpp"
#import "loading.hxx"
#include <fstream>
#define FMT_HEADER_ONLY
#include "fmt/core.h"
#include <math.h>
#include <time.h>
#import "../JRMemory/JRMemory.framework/Headers/MemScan.h"

void AiPlayer2();
void Tele10M();
void RunFlyV2();

Vector3 SavedMapMarker = {0, 0, 0};
bool HasMapMarker = false;
bool CHECKPLAYER = false;
bool CheckWall1 = false;
bool SpinBot390 = false;
bool FlyHack = false;     // Biến bật/tắt Fly cao
bool FlyV2 = false;
bool RevealEnemy = false; // Biến bật/tắt Reveal Enemy

float speedvalue = 0.0f;
float flySpeed = 0.0f;
float flyHeight = 0.0f;   
float FireDelay = 0.005f;

struct Vars_t
{
    float MenuAlpha = 1.0f;
    bool Enable = {};
    bool AimbotEnable = {};
    bool Aimbot = {};
    bool ShowFovCircle = false; 
    bool EnemyCount = false; // Biến bật/tắt số lượng địch
    bool ShowFlyMenu = false;   // Hiển thị nút menu nổi Fly


    float AimFov = 360.0f;
    int AimCheck = {};
    bool ESPCount = {};
    int LineMode = 0;
    int AimType = {};
    int AimWhen = 3;
    int AimMode = 2;
    bool isAimFov = {};
    int AimHitbox = 0;
    const char* aimHitboxes[3] = {"Head", "Neck", "Body"};
    const char *dir[4] = {"None", "Fire", "Scope", "Fire Or Scope"};
    const char *aimModes[1] = {"AimFov"};
    bool VisibleCheck = true;
    bool lines = {};
    bool LineTop = false;
    bool LineBottom = false;
    bool Box = {};
    bool Outline = {};
    bool Name = {};
    bool Health = {};
    bool Distance = {};
    bool fovaimglow = {};
    bool circlepos = {};
    bool skeleton = {};
    bool OOF = {};
    bool enemycount = {};
    float fovLineColor[4] = {1.0f, 1.0f, 0.0f, 1.0f};
    ImVec4 boxColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    float AimSpeed = 10.0f;
    bool IgnoreKnocked = true;
    bool AiPlayer2 = false;
    bool Tele10M = false;
    bool ShowFlyAlturaButton = false;
    bool ShowAiPlayer2Button = false;
    bool ShowTele10MButton = false;
    bool ShowFlyV2Button = false; 

} Vars;

struct HitObjectInfo {
    void *klass;
    void *monitor;
    bool m_IsInPool;
    void *HitObject;
    void *HitCollider;
    Vector3 HitLocation;
    Vector3 HitNormal;
    Vector3 RayDir;
    Vector3 StartPosition;
    int32_t Damage;
    float Distance;
    int32_t ActorLayer;
    int32_t HitGroup;
    void *HitPhysicMaterial;
    bool IgnoreHappens;
    bool ViewBlocked;
    struct Vector3 OrigStartPosition;
    uint8_t SpecialHitType;
    uint32_t SpecialHitLevelObjID;
};

class game_sdk_t;
extern game_sdk_t *game_sdk;

#define FMT_HEADER_ONLY
#include "fmt/core.h"

class game_sdk_t
{
public:
    void init();
    int (*GetHp)(void *player);
    void *(*Curent_Match)();
    void *(*GetLocalPlayer)(void *Game);
    void *(*GetHeadPositions)(void *player);
    Vector3 (*get_position)(void *player);
    void *(*Component_GetTransform)(void *player);
    void *(*get_camera)();
    Vector3 (*WorldToViewpoint)(void*, Vector3, int);
    bool (*get_isVisible)(void *player);
    bool (*get_isLocalTeam)(void *player);
    bool (*get_IsDieing)(void *player);
    int (*get_MaxHP)(void *player);
    Vector3 (*GetForward)(void *player);
    void (*set_aim)(void *, Quaternion look);
    bool (*get_IsSighting)(void *player);
    bool (*get_IsFiring)(void *player);
    monoString *(*name)(void *player);
    void *(*_GetHeadPositions)(void *);
    void *(*_newHipMods)(void *);
    void *(*_GetLeftAnkleTF)(void *);
    void *(*_GetRightAnkleTF)(void *);
    void *(*_GetLeftToeTF)(void *);
    void *(*_GetRightToeTF)(void *);
    void *(*_getLeftHandTF)(void *);
    void *(*_getRightHandTF)(void *);
    void *(*_getLeftForeArmTF)(void *);
    void *(*_getRightForeArmTF)(void *);
};

game_sdk_t *game_sdk = new game_sdk_t();

void game_sdk_t::init()
{
    this->GetHp = (int (*)(void *))getRealOffset(oxo("0x54A4CA4"));
    this->Curent_Match = (void *(*)())getRealOffset(oxo("0x5997610"));
    this->GetLocalPlayer = (void *(*)(void *))getRealOffset(oxo("0x304E1A4"));
    this->GetHeadPositions = (void *(*)(void *))getRealOffset(oxo("0x54C43D4"));
    this->get_position = (Vector3(*)(void *))getRealOffset(oxo("0x929B730"));
    this->Component_GetTransform = (void *(*)(void *))getRealOffset(oxo("0x9289418"));
    this->get_camera = (void *(*)())getRealOffset(oxo("0x922F64C"));
    this->WorldToViewpoint = (Vector3(*)(void*, Vector3, int))getRealOffset(oxo("0x922EFCC"));
    this->get_isVisible = (bool (*)(void *))getRealOffset(oxo("0x543737C"));
    this->get_isLocalTeam = (bool (*)(void *))getRealOffset(oxo("0x5450FE4"));
    this->get_IsDieing = (bool (*)(void *))getRealOffset(oxo("0x5418A3C"));
    this->get_MaxHP = (int (*)(void *))getRealOffset(oxo("0x54A4DB4"));
    this->GetForward = (Vector3(*)(void *))getRealOffset(oxo("0x929C128"));
    this->set_aim = (void (*)(void *, Quaternion))getRealOffset(oxo("0x5433004"));
    this->get_IsSighting = (bool (*)(void *))getRealOffset(oxo("0x5425F84"));
    this->get_IsFiring = (bool (*)(void *))getRealOffset(oxo("0x541B560"));
    this->name = (monoString * (*)(void *player)) getRealOffset(oxo("0x542D3A4"));
    this->_GetHeadPositions = (void *(*)(void *))getRealOffset(oxo("0x54C43D4"));
    this->_newHipMods = (void *(*)(void *))getRealOffset(oxo("0x54C4584"));
    this->_GetLeftAnkleTF = (void *(*)(void *))getRealOffset(oxo("0x54C49D4"));
    this->_GetRightAnkleTF = (void *(*)(void *))getRealOffset(oxo("0x54C4AE0"));
    this->_GetLeftToeTF = (void *(*)(void *))getRealOffset(oxo("0x54C4BEC"));
    this->_GetRightToeTF = (void *(*)(void *))getRealOffset(oxo("0x54C4CF8"));
    this->_getLeftHandTF = (void *(*)(void *))getRealOffset(oxo("0x54320D8"));
    this->_getRightHandTF = (void *(*)(void *))getRealOffset(oxo("0x54321DC"));
    this->_getLeftForeArmTF = (void *(*)(void *))getRealOffset(oxo("0x54322E0"));
    this->_getRightForeArmTF = (void *(*)(void *))getRealOffset(oxo("0x54323E4"));
}

bool IsGod(void *player){
    return *(bool *)((uint64_t) player + 0xFAC);
}

void *get_gameObject(void *Pthis)
{
    return ((void* (*)(void *))getRealOffset(0x9289468))(Pthis);
}

static void *GetWeaponOnHand1(void *local) {
    void *(*_GetWeaponOnHand1)(void *local) = (void *(*)(void *))getRealOffset(0x542CBD4);
    return _GetWeaponOnHand1(local);
}

static Vector3 Transform_INTERNAL_GetPosition(void *transform) {
    if (!transform) return Vector3::zero();
    Vector3 out = Vector3::zero();
    void (*_Transform_INTERNAL_GetPosition)(void *transform, Vector3 * out) = (void (*)(void *, Vector3 *))getRealOffset(ENCRYPTOFFSET("0x929B794"));
    _Transform_INTERNAL_GetPosition(transform, &out);
    return out;
}

static void Transform_INTERNAL_SetRotation(void *transform, Quaternion quat) {
    if (!transform) return;
    void (*_Transform_INTERNAL_SetRotation)(void *transform, Quaternion in) = (void (*)(void *, Quaternion))getRealOffset(0x929BBD0);
    _Transform_INTERNAL_SetRotation(transform, quat);
}

static void Transform_INTERNAL_SetPosition(void *player, Vvector3 inn) {
   void (*_Transform_INTERNAL_SetPosition)(void *transform, Vvector3 in) = (void (*)(void *, Vvector3))getRealOffset(oxo("0x929B86C"));
    _Transform_INTERNAL_SetPosition(player, inn);
}

static void Transform_INTERNAL_SetPosition(void *transform, Vector3 pos) {
    if (!transform) return;
    void (*_Transform_INTERNAL_SetPosition)(void *transform, Vector3 in) = (void (*)(void *, Vector3))getRealOffset(0x929B86C); 
    _Transform_INTERNAL_SetPosition(transform, pos);
}


void ProcessMovement(void* LocalPlayer) {
    if (!LocalPlayer) return;

    // if (speedvalue > 0) {
    //     void* PlayerAttributes = *(void**)((uint64_t)LocalPlayer + 0x700);
    //     if (PlayerAttributes != nullptr) {
    //         *(float *)((long)PlayerAttributes + 0x270) = speedvalue; 
    //     }
    // }

    
    if (flySpeed > 0) {
        float speed = (flySpeed > 6.0f) ? 6.0f : flySpeed; 

        void* playerTransform = game_sdk->Component_GetTransform(LocalPlayer);
        if (playerTransform) {
            Vector3 currentPos = Transform_INTERNAL_GetPosition(playerTransform);
            
            void* mainCamera = game_sdk->get_camera();
            if (mainCamera) {
                void* camTransform = game_sdk->Component_GetTransform(mainCamera);
                if (camTransform) {
                    Vector3 forward = game_sdk->GetForward(camTransform);
                    
                    Vector3 newPos;
                    newPos.x = currentPos.x + (forward.x * speed);
                    newPos.y = (flyHeight > 0) ? flyHeight : currentPos.y; 
                    newPos.z = currentPos.z + (forward.z * speed);

                    Transform_INTERNAL_SetPosition(playerTransform, newPos);
                }
            }
        }
    }
}

void *GetClosestEnemy();

float spinAngle = 0.0f;

void RotatePlayer360(void* player) {
    if (!SpinBot390 || player == nullptr) return;
    
    void* transform = game_sdk->Component_GetTransform(player);
    if (!transform) return;

    static float spinAngle = 0.0f;
    
    // ===== TĂNG TỐC XOAY KHI CHẠY =====
    float speed = Vars.AimSpeed;
    
    // Kiểm tra nếu đang di chuyển thì xoay nhanh hơn
    bool isMoving = false;
    // Có thể check vận tốc từ player nếu biết offset
    
    spinAngle += speed * (isMoving ? 1.5f : 0.8f);
    
    if (spinAngle >= 360.0f) {
        spinAngle -= 360.0f;
    }

    float rad = spinAngle * (M_PI / 180.0f);
    Quaternion rot;
    rot.x = 0.0f;
    rot.y = sin(rad / 2.0f);
    rot.z = 0.0f;
    rot.w = cos(rad / 2.0f);

    Transform_INTERNAL_SetRotation(transform, rot);
}

namespace Camera$$WorldToScreen
{
    ImVec2 Regular(Vector3 pos) {
        auto cam = game_sdk->get_camera();
        if (!cam) return {0,0};

        Vector3 worldPoint = game_sdk->WorldToViewpoint(cam, pos, 2);
        
        if (worldPoint.z <= 0.01f) return {-9999.0f, -9999.0f};

        int ScreenWidth = ImGui::GetIO().DisplaySize.x;
        int ScreenHeight = ImGui::GetIO().DisplaySize.y;

        float x = ScreenWidth * worldPoint.x;
        float y = ScreenHeight - worldPoint.y * ScreenHeight;

        return {x, y};
    }

    ImVec2 Checker(Vector3 pos, bool &checker) {
        auto cam = game_sdk->get_camera();  
        if (!cam) { checker = false; return {0, 0}; }
       
        Vector3 worldPoint = game_sdk->WorldToViewpoint(cam, pos, 4);
       
        int ScreenWidth = ImGui::GetIO().DisplaySize.x;
        int ScreenHeight = ImGui::GetIO().DisplaySize.y;
       
        float x = ScreenWidth * worldPoint.x;
        float y = ScreenHeight - worldPoint.y * ScreenHeight;
      
        // Nới rộng biên giới hạn (-100 đến Screen + 100) để chống mất khung hình đột ngột gây chớp nháy
        checker = (worldPoint.z > 0.01f && x >= -100 && x <= ScreenWidth + 100 && y >= -100 && y <= ScreenHeight + 100);
      
        return {x, y};
    }
}

Vector3 GetBonePosition(void *player, void *(*transformGetter)(void *)) {
    if (!player || !transformGetter) return Vector3::zero();
    void *transform = transformGetter(player);
    if (!transform) return Vector3::zero();
    void *compTrans = game_sdk->Component_GetTransform(transform);
    if (!compTrans) return Vector3::zero();
    return game_sdk->get_position(compTrans);
}

Vector3 GetHitboxPosition(void* player, int hitbox) {
    if (!player) return Vector3::zero();
    
    switch (hitbox) {
        case 0: return GetBonePosition(player, game_sdk->GetHeadPositions);
        case 1: {
            Vector3 headPos = GetBonePosition(player, game_sdk->GetHeadPositions);
            return headPos == Vector3::zero() ? headPos : Vector3(headPos.x, headPos.y - 0.2f, headPos.z);
        }
        case 2: {
            Vector3 headPos = GetBonePosition(player, game_sdk->GetHeadPositions);
            return headPos == Vector3::zero() ? headPos : Vector3(headPos.x, headPos.y - 0.4f, headPos.z);
        }
        default: return GetBonePosition(player, game_sdk->GetHeadPositions);
    }
}

Vector3 getPosition(void *player) {
    if (!player) return Vector3::zero();
    void *compTrans = game_sdk->Component_GetTransform(player);
    if (!compTrans) return Vector3::zero();
    return game_sdk->get_position(compTrans);
}

Vector3 GetHeadPosition(void *player) {
    if (!player) return Vector3::zero();
    void *headPos = game_sdk->GetHeadPositions(player);
    if (!headPos) return Vector3::zero();
    return game_sdk->get_position(headPos);
}

static Vector3 CameraMain(void *player) {
    if (!player) return Vector3::zero();
    void* camTransform = *(void **)((uint64_t)player + oxo("0x388"));
    if (!camTransform) return Vector3::zero();
    return game_sdk->get_position(camTransform);
}

Quaternion GetRotationToTheLocation(Vector3 Target, float Height, Vector3 MyEnemy) {
    Vector3 direction = (Target + Vector3(0, Height, 0)) - MyEnemy;
    return Quaternion::LookRotation(direction, Vector3(0, 1, 0));
}

Quaternion GetCurrentRotation(void* player) {
    if (!player) return Quaternion();
    void* transform = game_sdk->Component_GetTransform(player);
    if (!transform) return Quaternion();
    return Quaternion::LookRotation(game_sdk->GetForward(transform), Vector3(0, 1, 0));
}

#include "Helper/Ext.h"

class tanghinh {
public:
    static Vector3 Transform_GetPosition(void *transform) {
        if (!transform) return Vector3::zero();
        Vector3 out = Vector3::zero();
        void (*_Transform_GetPosition)(void *transform, Vector3 *out) = (void (*)(void *, Vector3 *))getRealOffset(oxo("0x929B794"));
        _Transform_GetPosition(transform, &out);
        return out;
    }

    static void *Player_GetHeadCollider(void *player)
    {
        void *(*_Player_GetHeadCollider)(void *players) = (void *(*)(void *))getRealOffset(oxo("0x54310FC"));
        return _Player_GetHeadCollider(player);
    }

    static bool Physics_Raycast(Vector3 camLocation, Vector3 headLocation, unsigned int LayerID, void *collider)
    {
        bool (*_Physics_Raycast)(Vector3 camLocation, Vector3 headLocation, unsigned int LayerID, void *collider) = (bool (*)(Vector3, Vector3, unsigned int, void *))getRealOffset(oxo("0x605C004"));
        return _Physics_Raycast(camLocation, headLocation, LayerID, collider);
    }

    static bool isVisible(void *enemy) {
        if (!enemy) return false;
        
        void* cam = game_sdk->get_camera();
        if (!cam) return false;
        void* camTrans = game_sdk->Component_GetTransform(cam);
        if (!camTrans) return false;

        void* headCol = Player_GetHeadCollider(enemy);
        if (!headCol) return false;
        void* targetTrans = game_sdk->Component_GetTransform(headCol);
        if (!targetTrans) return false;

        void *hitObj = NULL;
        auto Camera = Transform_GetPosition(camTrans);
        auto Target = Transform_GetPosition(targetTrans);
        return !Physics_Raycast(Camera, Target, 12, &hitObj);
    }
};

void DrawSkeleton(void *player, ImDrawList *drawList)
{
    if (!player || !drawList) return;
    
    bool isPlayerVisible = tanghinh::isVisible(player);
    Vector3 headPos = GetBonePosition(player, game_sdk->_GetHeadPositions);
    Vector3 hipPos = GetBonePosition(player, game_sdk->_newHipMods);
    Vector3 leftAnklePos = GetBonePosition(player, game_sdk->_GetLeftAnkleTF);
    Vector3 rightAnklePos = GetBonePosition(player, game_sdk->_GetRightAnkleTF);
    Vector3 leftToePos = GetBonePosition(player, game_sdk->_GetLeftToeTF);
    Vector3 rightToePos = GetBonePosition(player, game_sdk->_GetRightToeTF);
    Vector3 leftHandPos = GetBonePosition(player, game_sdk->_getLeftHandTF);
    Vector3 rightHandPos = GetBonePosition(player, game_sdk->_getRightHandTF);
    Vector3 leftForeArmPos = GetBonePosition(player, game_sdk->_getLeftForeArmTF);
    Vector3 rightForeArmPos = GetBonePosition(player, game_sdk->_getRightForeArmTF);

    bool visible = false;
    ImVec2 headScreen = Camera$$WorldToScreen::Checker(headPos, visible);
    if (!visible) return;

    ImVec2 hipScreen = Camera$$WorldToScreen::Regular(hipPos);
    ImVec2 leftAnkleScreen = Camera$$WorldToScreen::Regular(leftAnklePos);
    ImVec2 rightAnkleScreen = Camera$$WorldToScreen::Regular(rightAnklePos);
    ImVec2 leftToeScreen = Camera$$WorldToScreen::Regular(leftToePos);
    ImVec2 rightToeScreen = Camera$$WorldToScreen::Regular(rightToePos);
    ImVec2 leftHandScreen = Camera$$WorldToScreen::Regular(leftHandPos);
    ImVec2 rightHandScreen = Camera$$WorldToScreen::Regular(rightHandPos);
    ImVec2 leftForeArmScreen = Camera$$WorldToScreen::Regular(leftForeArmPos);
    ImVec2 rightForeArmScreen = Camera$$WorldToScreen::Regular(rightForeArmPos);
    
    ImColor boneColor = isPlayerVisible ? ImColor(0, 255, 0) : ImColor(255, 255, 255);
    float thickness = 1.0f;

    drawList->AddCircle(headScreen, 2.0f, boneColor, 12, thickness);
    drawList->AddLine(headScreen, hipScreen, boneColor, thickness);
    drawList->AddLine(headScreen, leftForeArmScreen, boneColor, thickness);
    drawList->AddLine(headScreen, rightForeArmScreen, boneColor, thickness);
    drawList->AddLine(leftForeArmScreen, leftHandScreen, boneColor, thickness);
    drawList->AddLine(rightForeArmScreen, rightHandScreen, boneColor, thickness);
    drawList->AddLine(hipScreen, leftAnkleScreen, boneColor, thickness);
    drawList->AddLine(hipScreen, rightAnkleScreen, boneColor, thickness);
    drawList->AddLine(leftAnkleScreen, leftToeScreen, boneColor, thickness);
    drawList->AddLine(rightAnkleScreen, rightToeScreen, boneColor, thickness);
}

bool isFov(Vector3 vec1, Vector3 vec2, int radius)
{
    int x = vec1.x;
    int y = vec1.y;
    int x0 = vec2.x;
    int y0 = vec2.y;
    if ((pow(x - x0, 2) + pow(y - y0, 2)) <= pow(radius, 2))
    {
        return true;
    }
    return false;
}


void *GetClosestEnemy()
{
    try
    {

        float shortestDistance = 9999.0f;
        void *closestEnemy = NULL;

        void *get_MatchGame = game_sdk->Curent_Match();
        if (!get_MatchGame) return NULL;

        void *LocalPlayer = game_sdk->GetLocalPlayer(get_MatchGame);
        if (!LocalPlayer || !game_sdk->Component_GetTransform(LocalPlayer)) return NULL;

        if (!Vars.Enable) return NULL;

        Dictionary<uint8_t *, void **> *players = *(Dictionary<uint8_t *, void **> **)((long)get_MatchGame + oxo("0x148"));
        if (!players) return NULL;

        void* camera = game_sdk->get_camera();
        if (!camera) return NULL;
        
        void* camTransform = game_sdk->Component_GetTransform(camera);  // ← THÊM DÒNG NÀY
        if (!camTransform) return NULL;

        for (int u = 0; u < players->getSize(); u++)
        {
            void *player = players->getValues()[u];
            if (!player) continue;
            if (player == LocalPlayer) continue;
            if (!game_sdk->get_MaxHP(player)) continue;
            if (game_sdk->get_IsDieing(player)) continue;
            if (!game_sdk->get_isVisible(player)) continue;
            if (game_sdk->get_isLocalTeam(player)) continue;

            Vector3 PlayerPos = getPosition(player);
            Vector3 LocalPlayerPos = getPosition(LocalPlayer);

            ImVec2 screenPos = Camera$$WorldToScreen::Regular(PlayerPos);
            bool isFov1 = isFov(Vector3(screenPos.x, screenPos.y), Vector3(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2), Vars.AimFov);

            float distance = Vector3::Distance(LocalPlayerPos, PlayerPos);

            if (distance < 200)
            {
                Vector3 targetDir = Vector3::Normalized(PlayerPos - LocalPlayerPos);
                float angle = Vector3::Angle(targetDir, game_sdk->GetForward(camTransform)) * 100.0f;
                if (angle <= Vars.AimFov && isFov1 && angle < shortestDistance)
                {
                    if (tanghinh::isVisible(player))
                    {
                        shortestDistance = angle;
                        closestEnemy = player;
                    }
                }
            }
        }

        return closestEnemy;
    }
    catch (...)
    {
        return NULL;
    }
}

void *GetClosestEnemysilent()
{
    try
    {
        float shortestDistance = 99999.0f;
        void *closestEnemy = NULL;

        void *get_MatchGame = game_sdk->Curent_Match();
        if (!get_MatchGame) return NULL;

        void *LocalPlayer = game_sdk->GetLocalPlayer(get_MatchGame);
        if (!LocalPlayer || !game_sdk->Component_GetTransform(LocalPlayer)) return NULL;

        if (!Vars.Enable) return NULL;

        Dictionary<uint8_t *, void **> *players = *(Dictionary<uint8_t *, void **> **)((long) get_MatchGame + 0x148);
        if (!players ) return NULL;

        ImVec2 screenSize = ImGui::GetIO().DisplaySize;
        ImVec2 center(screenSize.x / 2, screenSize.y / 2);

        for (int i = 0; i < players->getSize(); i++) {
            void *Player = players->getValues()[i];

            if (!Player || Player == LocalPlayer) continue;
            if (!game_sdk->get_MaxHP(Player)) continue;
            if (game_sdk->get_IsDieing(Player)) continue;
            if (game_sdk->get_isLocalTeam(Player)) continue;
            if (IsGod(Player)) continue;

            int hp = game_sdk->GetHp(Player);
            if (Vars.IgnoreKnocked && hp <= 0) continue;

            bool isInsideCamera = false;
            Vector3 pos = getPosition(Player);
            ImVec2 screenPos = Camera$$WorldToScreen::Checker(pos, isInsideCamera);

            if (!isInsideCamera) continue;
            if (screenPos.x < 0 || screenPos.x > screenSize.x || screenPos.y < 0 || screenPos.y > screenSize.y) continue;

            if (CheckWall1)
            {
                if (!game_sdk->get_isVisible(Player)) continue;
                if (!tanghinh::isVisible(Player)) continue;
            }

            float dx = screenPos.x - center.x;
            float dy = screenPos.y - center.y;
            float screenDist = sqrtf(dx * dx + dy * dy);

            if (screenDist < shortestDistance)
            {
                shortestDistance = screenDist;
                closestEnemy = Player;
            }
        }

        return closestEnemy;
    }
    catch (...)
    {
        return NULL;
    }
}

// int SetDamage = 1;

// void *getItransform(void *itransform) {
//     void * (*_itransformNode)(void *_this) = (void*(*)(void*))getRealOffset(0x66F3DFC);
//     return _itransformNode(itransform);
// }

// static float get_Range(void *pthis)
// {
//     return ((float (*)(void *))getRealOffset(ENCRYPTOFFSET("0x5884080")))(pthis);
// }

// bool isEnemyInRangeWeapon(void *player, void *enemy, void* weapon)
// {
//     if (player != nullptr && enemy != nullptr && weapon != nullptr)
//     {
//         Vector3 EnemyHeadPosition = GetHeadPosition(enemy);
//         Vector3 PlayerHeadPosition = GetHeadPosition(player);
//         float distance = Vector3::Distance(PlayerHeadPosition, EnemyHeadPosition);
//         float range = get_Range(weapon);

//         if (distance <= range) {
//             return true;
//         }
//     }
//     return false;
// }

// Vector3 GetHipPosition(void* player) {
//     if(!player) return Vector3::zero();
//     void *HipITF= *(void **)((uint64_t) player + 0x640);
//     if(!HipITF) return Vector3::zero();
//     void *HipTF = getItransform(HipITF);
//     Vector3 Hip = Transform_INTERNAL_GetPosition(HipTF);
//     return Hip;
// }

void ProcessAimbot() {
    void *CurrentMatch = game_sdk->Curent_Match();
    if (!CurrentMatch) return;
    
    void *LocalPlayer = game_sdk->GetLocalPlayer(CurrentMatch);
    if (!LocalPlayer || !game_sdk->Component_GetTransform(LocalPlayer)) return;

    if (!Vars.Aimbot) return;
    
    void *closestEnemy = GetClosestEnemy();
    if (!closestEnemy || !game_sdk->Component_GetTransform(closestEnemy)) return;

    Vector3 EnemyLocation = GetHitboxPosition(closestEnemy, Vars.AimHitbox);
    if (EnemyLocation == Vector3::zero()) return;
    
    Vector3 PlayerLocation = CameraMain(LocalPlayer);
    if (PlayerLocation == Vector3::zero()) return;

    bool IsScopeOn = game_sdk->get_IsSighting(LocalPlayer);
    bool IsFiring = game_sdk->get_IsFiring(LocalPlayer);
    bool shouldAim =
        (Vars.AimWhen == 0) ||                        
        (Vars.AimWhen == 1 && IsFiring) ||             
        (Vars.AimWhen == 2 && IsScopeOn) ||           
        (Vars.AimWhen == 3 && (IsFiring || IsScopeOn)); 

    if (shouldAim && (!Vars.VisibleCheck || tanghinh::isVisible(closestEnemy))) {
        if (game_sdk->get_IsDieing(closestEnemy) && Vars.IgnoreKnocked) {
            float shortestDistance = 9999.0f;
            void *newTarget = NULL;
            Dictionary<uint8_t *, void **> *players = *(Dictionary<uint8_t *, void **> **)((long)CurrentMatch + oxo("0x148"));
            
            if (players) {
                for (int u = 0; u < players->getSize(); u++) {
                    void *Player = players->getValues()[u];
                    if (!Player || Player == LocalPlayer || !game_sdk->get_MaxHP(Player) || game_sdk->get_isLocalTeam(Player) || Player == closestEnemy)
                        continue;

                    if (Vars.IgnoreKnocked && game_sdk->get_IsDieing(Player)) continue;
                    if (Vars.VisibleCheck && !tanghinh::isVisible(Player)) continue;

                    Vector3 PlayerPos = GetHitboxPosition(Player, Vars.AimHitbox);
                    float distance = Vector3::Distance(PlayerLocation, PlayerPos);
                    if (distance < 300 && distance < shortestDistance) {
                        shortestDistance = distance;
                        newTarget = Player;
                    }
                }
            }

            if (newTarget) {
                EnemyLocation = GetHitboxPosition(newTarget, Vars.AimHitbox);
                closestEnemy = newTarget;
            } else {
                return;
            }
        }

        Quaternion TargetLook = GetRotationToTheLocation(EnemyLocation, 0.05f, PlayerLocation);
        game_sdk->set_aim(LocalPlayer, TargetLook);
    }
}

inline ImColor GetDynamicESPColor() {
    return ImColor(255, 255, 255, 255);
}

float speedvalue11 = 0.0f;

void get_players()
{
    ImDrawList *draw_list = ImGui::GetBackgroundDrawList();
    if (!draw_list) return;

    if (!Vars.Enable) return;

    try
    {
        ProcessAimbot();

        void *current_Match = game_sdk->Curent_Match();
        if (!current_Match) return;

        void *local_player = game_sdk->GetLocalPlayer(current_Match);
        if (!local_player) return;

        if (SpinBot390) {
        RotatePlayer360(local_player);
        }

        if (Vars.AiPlayer2) {
        AiPlayer2();
        }

        if (Vars.Tele10M) {
        Tele10M();
        }

        if (FlyV2) {
        RunFlyV2();
        }

        // if (flyHeight > 0) {
        //     if (game_sdk->get_IsFiring(local_player) || game_sdk->get_IsSighting(local_player)) {
        //         *(float *) ((long) game_sdk->Component_GetTransform(local_player) + 0x50) = 0; 
        //     } else {
        //         *(float *) ((long) game_sdk->Component_GetTransform(local_player) + 0x50) = flyHeight / 10; 
        //     }
        // }

        Dictionary<uint8_t *, void **> *players = *(Dictionary<uint8_t *, void **> **)((long)current_Match + 0x148);
        if (!players) return;

        void *camera = game_sdk->get_camera();
        if (!camera) return;
        
        void *camTransform = game_sdk->Component_GetTransform(camera);
        if (!camTransform) return;

        int activeEnemyCount = 0;

        for (int u = 0; u < players->getSize(); u++)
        {
            void *closestEnemy = players->getValues()[u];
            if (!closestEnemy) continue;
            if (!game_sdk->Component_GetTransform(closestEnemy)) continue;
            if (closestEnemy == local_player) continue;
            if (!game_sdk->get_MaxHP(closestEnemy)) continue;
            
            if (game_sdk->get_IsDieing(closestEnemy)) continue;
            
            if (!game_sdk->get_isVisible(closestEnemy)) continue;
            if (game_sdk->get_isLocalTeam(closestEnemy)) continue;

            Vector3 pos = getPosition(closestEnemy);
            Vector3 pos2 = getPosition(local_player);
            float distance = Vector3::Distance(pos, pos2);
            if (distance > 200.0f) continue;

            bool w2sc = false;
            ImVec2 pos_3 = Camera$$WorldToScreen::Checker(pos, w2sc);
            if (!w2sc) continue; 

            activeEnemyCount++;
            
            // LOGIC MỚI: Nếu địch gục hoặc chết -> Tự động chuyển màu dây sang ĐỎ, còn lại lấy màu động bình thường
            bool isDead = game_sdk->get_IsDieing(closestEnemy);
            ImColor line_color = isDead ? ImColor(255, 0, 0, 255) : GetDynamicESPColor();

            ImVec2 top_pos = Camera$$WorldToScreen::Regular(pos + Vector3(0, 1.6, 0));
            ImVec2 bot_pos = Camera$$WorldToScreen::Regular(pos);

            if (top_pos.x == -9999.0f || bot_pos.x == -9999.0f) continue;
            
            auto pmtXtop = top_pos.x;
            auto pmtXbottom = bot_pos.x;
            
            if (top_pos.x > bot_pos.x)
            {
                pmtXtop = bot_pos.x;
                pmtXbottom = top_pos.x;
            }
            
            float calculatedPosition = fabs((top_pos.y - bot_pos.y) * (0.0092f / 0.019f) / 2);

            ImRect rect(
                ImVec2(pmtXtop - calculatedPosition, top_pos.y),
                ImVec2(pmtXbottom + calculatedPosition, bot_pos.y));
                
            const auto &viewpos = game_sdk->get_position(camTransform);
            
            if (w2sc)
            {

        if (Vars.Box || Vars.lines)
{
    // 1. Kiểm tra trạng thái tầm nhìn của địch
    bool isEnemyVisible = tanghinh::isVisible(closestEnemy);
    
    // 2. Trạng thái địch chết (Tạm thời để false hoặc thay bằng hàm check máu/chết thực tế trong source của bạn)
    bool isDead = false; 

    // 3. Logic phân loại màu sắc:
    // - Địch Chết -> Màu Đỏ
    // - Địch Thấy -> Màu Xanh nước biển
    // - Địch Khuất / Trong tường -> Màu Trắng (Bạn có thể đổi thành (ImU32)currentESPColor nếu muốn đổi sang màu cầu vồng khi khuất)
    ImU32 finalESPColor;
    if (isDead) {
        finalESPColor = IM_COL32(255, 0, 0, 255); // Màu đỏ khi chết
    } 
    else if (isEnemyVisible) {
        finalESPColor = IM_COL32(0, 150, 255, 255); // Màu xanh nước biển khi thấy
    } 
    else {
        finalESPColor = IM_COL32(255, 255, 255, 255); // Màu trắng khi ở trong tường/khuất
    }

    // 4. Vẽ Dây ESP Line
    if (Vars.lines)
    {
        ImVec2 screenSize = ImGui::GetIO().DisplaySize;
        ImVec2 enemyPos = rect.GetCenter();

        if (Vars.LineMode == 0) {
            draw_list->AddLine(
                ImVec2(screenSize.x / 2.0f, 0.0f),
                enemyPos,
                finalESPColor, 
                2.5f
            );
        }
        else if (Vars.LineMode == 1) {
            draw_list->AddLine(
                ImVec2(screenSize.x / 2.0f, screenSize.y),
                enemyPos,
                finalESPColor, 
                2.5f
            );
        }
    }

// 5. Vẽ Corner Box (Khung 4 góc)
    if (Vars.Box)
    {
        float x = rect.Min.x;
        float y = rect.Min.y;
        float w = rect.GetWidth();
        float h = rect.GetHeight();

        float cornerLength = ImMin(ImMax(w / 5.0f, 3.0f), 15.0f);

        auto DrawCorner = [&](ImVec2 p1, ImVec2 p2, ImVec2 p3) {
            draw_list->AddLine(p1, p2, IM_COL32(0, 0, 0, 200), 2.5f);
            draw_list->AddLine(p1, p3, IM_COL32(0, 0, 0, 200), 2.5f);
            draw_list->AddLine(p1, p2, finalESPColor, 1.5f); 
            draw_list->AddLine(p1, p3, finalESPColor, 1.5f); 
        };

        DrawCorner(ImVec2(x, y), ImVec2(x + cornerLength, y), ImVec2(x, y + cornerLength));
        DrawCorner(ImVec2(x + w, y), ImVec2(x + w - cornerLength, y), ImVec2(x + w, y + cornerLength));
        DrawCorner(ImVec2(x, y + h), ImVec2(x + cornerLength, y + h), ImVec2(x, y + h - cornerLength));
        DrawCorner(ImVec2(x + w, y + h), ImVec2(x + w - cornerLength, y + h), ImVec2(x + w, y + h - cornerLength));
    }
}
                if (Vars.Name)
                {
                    auto pname = game_sdk->name(closestEnemy);
                    std::string names = "Tele: @Giabaovnios";
                    if (pname)
                        names = pname->toCPPString();
                    std::transform(names.begin(), names.end(), names.begin(), ::tolower);
                    auto playername = names;
                    std::string name = names;
                    ImVec2 text_size = verdana_smol->CalcTextSizeA(8, FLT_MAX, 0, names.c_str());
                    ImVec2 name_pos = {
                        rect.Min.x + (rect.GetWidth() / 2) - text_size.x / 2,
                        rect.Min.y - 2 - text_size.y};
                    AddText(verdana_smol, 8, false, Vars.Outline, name_pos, ImColor(255, 255, 255), name);
                }
                if (Vars.Health)
                {
                    auto health = game_sdk->GetHp(closestEnemy);
                    auto maxhealth = game_sdk->get_MaxHP(closestEnemy);
                    float health_multiplier = (float)health / (float)maxhealth;
                    float health_bar_pos = rect.Min.x - 4;
                    draw_list->AddLine({health_bar_pos, rect.Min.y - 1}, {health_bar_pos, rect.Max.y}, ImColor(0, 0, 0, 100), 3);
                    draw_list->AddLine({health_bar_pos - 0.5f, rect.Max.y}, {health_bar_pos - 0.5f, rect.Max.y - (rect.GetHeight() + 1) * health_multiplier}, ImColor(0, 255, 0), 3);
                    if (Vars.Outline)
                        draw_list->AddRect({health_bar_pos - 2, rect.Min.y - 1}, {health_bar_pos + 2, rect.Max.y + 1}, ImColor(0, 0, 0));
                    std::string hpstr = fmt::format(oxorany("{}HP"), static_cast<int>(health));
                    ImVec2 text_size_hp = pixel_smol->CalcTextSizeA(8, FLT_MAX, 0, hpstr.c_str());
                    ImVec2 text_pos = {
                        rect.Min.x + (rect.GetWidth() / 2) - text_size_hp.x / 2,
                        rect.Max.y};
                    AddText(pixel_smol, 8, false, true, text_pos, ImColor(0, 255, 0), hpstr.c_str());
                }
                if (Vars.Distance)
                {
                    std::string distancestr = fmt::format(oxorany("{}M"), static_cast<int>(distance));
                    ImVec2 distance_pos = {
                        rect.Max.x + 4,
                        rect.Min.y};
                    AddText(pixel_smol, 8, false, true, distance_pos, ImColor(255, 255, 255), distancestr.c_str());
                }
                if (Vars.circlepos)
                {
                    Draw3DCircle(pos, 1.0f, 0.5f, ImColor(255, 0, 0), 36, false, 0.5f);
                }
                if (Vars.skeleton)
                {
                    DrawSkeleton(closestEnemy, draw_list);
                }
            }
            if (Vars.OOF)
            {
                if ((pos_3.x < 0 || pos_3.x > disp.width) || (pos_3.y < 0 || pos_3.y > disp.height) || !w2sc)
                {
                    constexpr int maxpixels = 150;
                    int pixels = maxpixels;
                    if (w2sc)
                    {
                        if (pos_3.x < 0)
                            pixels = clamp((int)-pos_3.x, 0, (int)maxpixels);
                        if (pos_3.y < 0)
                            pixels = clamp((int)-pos_3.y, 0, (int)maxpixels);

                        if (pos_3.x > disp.width)
                            pixels = clamp((int)pos_3.x - (int)disp.width, 0, (int)maxpixels);
                        if (pos_3.y > disp.height)
                            pixels = clamp((int)pos_3.y - (int)disp.height, 0, (int)maxpixels);
                    }

                    float opacity = (float)pixels / (float)maxpixels;
                    float size = 3.5f;
                    Vector3 viewdir = game_sdk->GetForward(camTransform);
                    Vector3 targetdir = Vector3::Normalized(pos - viewpos);

                    float viewangle = atan2(viewdir.z, viewdir.x) * Rad2Deg;
                    float targetangle = atan2(targetdir.z, targetdir.x) * Rad2Deg;

                    if (viewangle < 0) viewangle += 360;
                    if (targetangle < 0) targetangle += 360;

                    float angle = targetangle - viewangle;

                    while (angle < 0) angle += 360;
                    while (angle > 360) angle -= 360;

                    angle = 360 - angle;
                    angle -= 90;
                    OtFovV1(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2, 90 + distance * 2,
                            angle - size,
                            angle + size,
                            ImColor(1.f, 1.f, 1.f, 1.f * opacity), 1);
                }
            }
        }
      // --- HIỂN THỊ SỐ LƯỢNG ĐỊCH (MÀU TRẮNG, GỌN GÀNG, CHÍNH GIỮA PHÍA TRÊN) ---
        if (Vars.EnemyCount)
        {
            // Nội dung chữ hiển thị (Đổi thành "Players: " hoặc "Người chơi: " tùy ý bạn)
            std::string countText = "Players: " + std::to_string(activeEnemyCount);
            
            // Kích thước chữ nhỏ vừa phải, không quá to (ví dụ: 20.0f)
            float fontSize = 20.0f; 
            
            // Tính toán để căn giữa màn hình chuẩn xác theo chiều ngang
            ImVec2 textCoord = ImGui::CalcTextSize(countText.c_str());
            float countPosX = (ImGui::GetIO().DisplaySize.x - textCoord.x) / 2.0f;
            
            // Đặt vị trí Y sát phía trên màn hình (ví dụ: 35.0f hoặc 40.0f)
            float countPosY = 38.0f; 
            
            ImU32 whiteColor = IM_COL32(255, 255, 255, 255);
            draw_list->AddText(NULL, fontSize, ImVec2(countPosX, countPosY), whiteColor, countText.c_str());
        }
    }
    catch (...)
    {
        return;
    }
}


// ===== TELE 10M (KÉO ĐỊCH) =====
void Tele10M() {
    if (!Vars.Enable || !Vars.Tele10M) return;

    void *match = game_sdk->Curent_Match();
    if (!match) return;

    void *local = game_sdk->GetLocalPlayer(match);
    if (!local || !game_sdk->Component_GetTransform(local)) return;

    void *localTF = game_sdk->Component_GetTransform(local);
    if (!localTF) return;

    Dictionary<uint8_t *, void **> *players = *(Dictionary<uint8_t *, void **> **)((long)match + oxo("0x148"));
    if (!players) return;

    Vector3 localPos = game_sdk->get_position(localTF);
    Vector3 forward = game_sdk->GetForward(localTF);

    float pullDistance = 4.0f;
    float maxDistance = 10.0f;

    for (int i = 0; i < players->getSize(); i++) {
        void *enemy = players->getValues()[i];
        if (!enemy || enemy == local) continue;

        void *enemyTF = game_sdk->Component_GetTransform(enemy);
        if (!enemyTF) continue;

        if (game_sdk->get_IsDieing(enemy)) continue;
        if (game_sdk->get_isLocalTeam(enemy)) continue;

        Vector3 enemyPos = game_sdk->get_position(enemyTF);
        float distance = Vector3::Distance(localPos, enemyPos);
        if (distance > maxDistance) continue;

        Vector3 targetPos = {
            localPos.x + (forward.x * pullDistance),
            localPos.y + 0.5f,
            localPos.z + (forward.z * pullDistance)
        };

        Transform_INTERNAL_SetPosition(enemyTF, Vvector3(targetPos.x, targetPos.y, targetPos.z));
    }
}


// ===== AI PLAYER2 (KÉO ĐỊCH) =====
void AiPlayer2() {
    if (!Vars.Enable || !Vars.AiPlayer2) return;

    void *match = game_sdk->Curent_Match();
    if (!match) return;

    void *local = game_sdk->GetLocalPlayer(match);
    if (!local || !game_sdk->Component_GetTransform(local)) return;

    void *localTF = game_sdk->Component_GetTransform(local);
    if (!localTF) return;

    Dictionary<uint8_t *, void **> *players = *(Dictionary<uint8_t *, void **> **)((long)match + oxo("0x148"));
    if (!players) return;

    Vector3 forward = game_sdk->GetForward(localTF);
    Vector3 leftDir = Vector3(-forward.z, 0.0f, forward.x);

    float pullStep = 1.5f;
    float returnStep = 0.4f;
    static int tick = 0;
    tick++;

    for (int i = 0; i < players->getSize(); i++) {
        void *enemy = players->getValues()[i];
        if (!enemy || enemy == local) continue;

        void *enemyTF = game_sdk->Component_GetTransform(enemy);
        if (!enemyTF) continue;

        if (game_sdk->get_IsDieing(enemy)) continue;
        if (game_sdk->get_isLocalTeam(enemy)) continue;

        Vector3 enemyPos = game_sdk->get_position(enemyTF);

        if (tick % 4 != 0) {
            enemyPos.x += leftDir.x * pullStep;
            enemyPos.z += leftDir.z * pullStep;
        } else {
            enemyPos.x -= leftDir.x * returnStep;
            enemyPos.z -= leftDir.z * returnStep;
        }

        Transform_INTERNAL_SetPosition(enemyTF, Vvector3(enemyPos.x, enemyPos.y, enemyPos.z));
    }
}


// ===== FLY V2 =====
void RunFlyV2() {
    if (!Vars.Enable || !FlyV2) return;
    
    void* match = game_sdk->Curent_Match();
    if (!match) return;
    
    void* local = game_sdk->GetLocalPlayer(match);
    if (!local) return;
    
    void* tf = game_sdk->Component_GetTransform(local);
    if (!tf) return;
    
    Vector3 pos = game_sdk->get_position(tf);
    pos.y += 10.0f;
    Transform_INTERNAL_SetPosition(tf, Vvector3(pos.x, pos.y, pos.z));
}

void aimbot()
{
    ImVec2 center = ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2);
    if (!Vars.Aimbot) return;
        
    ImDrawList *draw_list = ImGui::GetBackgroundDrawList();
    if (!draw_list) return;
        
    void *Match = game_sdk->Curent_Match();
    if (!Match) return;
        
    if (Vars.isAimFov)
    {
        if (Vars.fovaimglow)
        drawcircleglow(draw_list, center, Vars.AimFov, ImColor(255, 255, 255, 255), 999, 1, 12);
    else
        draw_list->AddCircle(center, Vars.AimFov, ImColor(255, 255, 255, 255), 100);
    }
    void *LocalPlayer = game_sdk->GetLocalPlayer(Match);
    if (!LocalPlayer) return;
        
    void *playertarget = GetClosestEnemy();
    if (!playertarget) return;
        
    ImVec2 EnemyLocation = Camera$$WorldToScreen::Regular(GetHeadPosition(playertarget));
    drawlineglow(draw_list, ImVec2(center.x, center.y), EnemyLocation, ImColor(255, 255, 255), 1, 3);
}

void draw_watermark()
{
    std::string claw = oxorany("");
    ImVec2 text_size = verdana_smol->calc_size(1, claw);
    ImVec2 text_pos(
        10, 
        ImGui::GetIO().DisplaySize.y - text_size.y - 10); 
        
    AddText(verdana_smol, 16, false, false, text_pos + ImVec2(1, 1), ImColor(0, 0, 0, 150), claw);
    
    static float hue = 0.0f;
    hue += ImGui::GetIO().DeltaTime * 0.1f;
    if (hue > 1.0f)
        hue = 0.0f;
        
    ImColor rainbow = ImColor::HSV(hue, 0.8f, 0.8f);
    AddText(verdana_smol, 16, false, false, text_pos, rainbow, claw);
    
    ImDrawList *draw_list = ImGui::GetBackgroundDrawList();
    draw_list->AddLine(
        ImVec2(text_pos.x, text_pos.y + text_size.y + 2),
        ImVec2(text_pos.x + text_size.x, text_pos.y + text_size.y + 2),
        rainbow,
        2.0f);
}



// ===== AI PLAYER2 =====
@interface AiPlayer2Helper : NSObject
@property (nonatomic, strong) UIButton *container;
@property (nonatomic, strong) UISwitch *swAiPlayer2;
+ (instancetype)shared;
- (void)updateUI;
@end

@implementation AiPlayer2Helper
+ (instancetype)shared {
    static AiPlayer2Helper *inst = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{ inst = [[AiPlayer2Helper alloc] init]; });
    return inst;
}

- (void)updateUI {
    dispatch_async(dispatch_get_main_queue(), ^{
        if (Vars.ShowAiPlayer2Button) {
            if (self.container) return;

            self.container = [[UIButton alloc] initWithFrame:CGRectMake(305, 320, 58, 54)];
            self.container.backgroundColor = UIColor.clearColor;
            self.container.layer.cornerRadius = 13;
            self.container.clipsToBounds = YES;
            self.container.layer.zPosition = 99999;

            UILabel *label = [[UILabel alloc] initWithFrame:CGRectMake(0, 1, 58, 20)];
            label.text = @"Ai Player";
            label.font = [UIFont fontWithName:@"CourierNewPS-BoldMT" size:9];
            label.textColor = UIColor.blackColor;
            label.textAlignment = NSTextAlignmentCenter;
            [self.container addSubview:label];

            self.swAiPlayer2 = [[UISwitch alloc] initWithFrame:CGRectMake(3.5, 20, 51, 31)];
            self.swAiPlayer2.onTintColor = [UIColor colorWithRed:0.10 green:0.65 blue:0.35 alpha:1.0];
            self.swAiPlayer2.on = Vars.AiPlayer2;
            [self.swAiPlayer2 addTarget:self
                                 action:@selector(swAiPlayer2Changed:)
                       forControlEvents:UIControlEventValueChanged];
            [self.container addSubview:self.swAiPlayer2];

            UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:self
                                                                                  action:@selector(drag:)];
            [self.container addGestureRecognizer:pan];

            UIWindow *window = UIApplication.sharedApplication.windows.firstObject;
            if (window) {
                [window addSubview:self.container];
            }
        } else {
            if (self.container) {
                [self.container removeFromSuperview];
                self.container = nil;
            }
        }
    });
}

- (void)swAiPlayer2Changed:(UISwitch *)sender {
    Vars.AiPlayer2 = sender.isOn;
}

- (void)drag:(UIPanGestureRecognizer *)p {
    UIView *v = p.view;
    CGPoint t = [p translationInView:v.superview];
    CGPoint newCenter = CGPointMake(v.center.x + t.x, v.center.y + t.y);
    
    CGRect bounds = v.superview.bounds;
    if (newCenter.x < 30) newCenter.x = 30;
    if (newCenter.x > bounds.size.width - 30) newCenter.x = bounds.size.width - 30;
    if (newCenter.y < 30) newCenter.y = 30;
    if (newCenter.y > bounds.size.height - 30) newCenter.y = bounds.size.height - 30;
    
    v.center = newCenter;
    [p setTranslation:CGPointZero inView:v.superview];
}
@end


// ===== TELE 10M HELPER =====
@interface Tele10MHelper : NSObject
@property (nonatomic, strong) UIButton *container;
@property (nonatomic, strong) UISwitch *swTele10M;
+ (instancetype)shared;
- (void)updateUI;
@end

@implementation Tele10MHelper
+ (instancetype)shared {
    static Tele10MHelper *inst = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{ inst = [[Tele10MHelper alloc] init]; });
    return inst;
}

- (void)updateUI {
    dispatch_async(dispatch_get_main_queue(), ^{
        if (Vars.ShowTele10MButton) {
            if (self.container) return;

            self.container = [[UIButton alloc] initWithFrame:CGRectMake(305, 290, 58, 54)];
            self.container.backgroundColor = UIColor.clearColor;
            self.container.layer.cornerRadius = 13;
            self.container.clipsToBounds = YES;
            self.container.layer.zPosition = 99999;

            UILabel *label = [[UILabel alloc] initWithFrame:CGRectMake(0, 1, 58, 20)];
            label.text = @"Tele 10M";
            label.font = [UIFont fontWithName:@"CourierNewPS-BoldMT" size:9];
            label.textColor = UIColor.blackColor;
            label.textAlignment = NSTextAlignmentCenter;
            [self.container addSubview:label];

            self.swTele10M = [[UISwitch alloc] initWithFrame:CGRectMake(3.5, 20, 51, 31)];
            self.swTele10M.onTintColor = [UIColor colorWithRed:0.0 green:0.6 blue:1.0 alpha:1.0];
            self.swTele10M.on = Vars.Tele10M;
            [self.swTele10M addTarget:self
                                action:@selector(swTele10MChanged:)
                      forControlEvents:UIControlEventValueChanged];
            [self.container addSubview:self.swTele10M];

            UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:self
                                                                                  action:@selector(drag:)];
            [self.container addGestureRecognizer:pan];

            UIWindow *window = UIApplication.sharedApplication.windows.firstObject;
            if (window) {
                [window addSubview:self.container];
            }
        } else {
            if (self.container) {
                [self.container removeFromSuperview];
                self.container = nil;
            }
        }
    });
}

- (void)swTele10MChanged:(UISwitch *)sender {
    Vars.Tele10M = sender.isOn;
}

- (void)drag:(UIPanGestureRecognizer *)p {
    UIView *v = p.view;
    CGPoint t = [p translationInView:v.superview];
    CGPoint newCenter = CGPointMake(v.center.x + t.x, v.center.y + t.y);
    
    CGRect bounds = v.superview.bounds;
    if (newCenter.x < 30) newCenter.x = 30;
    if (newCenter.x > bounds.size.width - 30) newCenter.x = bounds.size.width - 30;
    if (newCenter.y < 30) newCenter.y = 30;
    if (newCenter.y > bounds.size.height - 30) newCenter.y = bounds.size.height - 30;
    
    v.center = newCenter;
    [p setTranslation:CGPointZero inView:v.superview];
}
@end


// ===== FLY V2 HELPER =====
@interface FlyV2Helper : NSObject
@property (nonatomic, strong) UIButton *container;
@property (nonatomic, strong) UISwitch *swFlyV2;
+ (instancetype)shared;
- (void)updateUI;
@end

@implementation FlyV2Helper
+ (instancetype)shared {
    static FlyV2Helper *inst = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{ inst = [[FlyV2Helper alloc] init]; });
    return inst;
}

- (void)updateUI {
    dispatch_async(dispatch_get_main_queue(), ^{
        if (Vars.ShowFlyV2Button) {
            if (self.container) return;

            self.container = [[UIButton alloc] initWithFrame:CGRectMake(305, 240, 58, 54)];
            self.container.backgroundColor = UIColor.clearColor;
            self.container.layer.cornerRadius = 13;
            self.container.clipsToBounds = YES;
            self.container.layer.zPosition = 99999;

            UILabel *label = [[UILabel alloc] initWithFrame:CGRectMake(0, 1, 58, 20)];
            label.text = @"Fly V2";
            label.font = [UIFont fontWithName:@"CourierNewPS-BoldMT" size:9];
            label.textColor = UIColor.blackColor;
            label.textAlignment = NSTextAlignmentCenter;
            [self.container addSubview:label];

            self.swFlyV2 = [[UISwitch alloc] initWithFrame:CGRectMake(3.5, 20, 51, 31)];
            self.swFlyV2.onTintColor = [UIColor colorWithRed:0.10 green:0.80 blue:0.90 alpha:1.0];
            self.swFlyV2.on = FlyV2;
            [self.swFlyV2 addTarget:self
                             action:@selector(swFlyV2Changed:)
                   forControlEvents:UIControlEventValueChanged];
            [self.container addSubview:self.swFlyV2];

            UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:self
                                                                                  action:@selector(drag:)];
            [self.container addGestureRecognizer:pan];

            UIWindow *window = UIApplication.sharedApplication.windows.firstObject;
            if (window) {
                [window addSubview:self.container];
            }
        } else {
            if (self.container) {
                [self.container removeFromSuperview];
                self.container = nil;
            }
        }
    });
}

- (void)swFlyV2Changed:(UISwitch *)sender {
    FlyV2 = sender.isOn;
}

- (void)drag:(UIPanGestureRecognizer *)p {
    UIView *v = p.view;
    CGPoint t = [p translationInView:v.superview];
    CGPoint newCenter = CGPointMake(v.center.x + t.x, v.center.y + t.y);
    
    CGRect bounds = v.superview.bounds;
    if (newCenter.x < 30) newCenter.x = 30;
    if (newCenter.x > bounds.size.width - 30) newCenter.x = bounds.size.width - 30;
    if (newCenter.y < 30) newCenter.y = 30;
    if (newCenter.y > bounds.size.height - 30) newCenter.y = bounds.size.height - 30;
    
    v.center = newCenter;
    [p setTranslation:CGPointZero inView:v.superview];
}
@end