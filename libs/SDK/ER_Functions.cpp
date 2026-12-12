#pragma once
#include "ER_Functions.h"
#include "Memory.h"

namespace ELDENRING
{
    static __int64 rva = 0;

    __int64 GetWorldChrManIns()
    {
        if (!g_Memory.GetProcessInfo().dwModuleBase)
            return 0;

        return g_Memory.Read<__int64>(g_Memory.GetProcessInfo().dwModuleBase + offsets::gWorldChrManIns);
    }

    __int64 GetCameraManIns()
    {
        if (!g_Memory.GetProcessInfo().dwModuleBase)
            return 0;

        return g_Memory.Read<__int64>(g_Memory.GetProcessInfo().dwModuleBase + offsets::gCameraManIns);
    }

    __int64 GetRenderManIns()
    {
        if (!g_Memory.GetProcessInfo().dwModuleBase)
            return 0;  

        return g_Memory.Read<__int64>(g_Memory.GetProcessInfo().dwModuleBase + offsets::gRenderManIns);
    }

    __int64 GetLocalPlayer()
    {
        auto world = GetWorldChrManIns();
        if (!world)
            return 0;

        return g_Memory.Read<__int64>(world + offsetof(classes::WorldCharManImp, classes::WorldCharManImp::pLocalPlayer));
    }

    __int64 GetLocalPlayerIns()
    {
        auto world = GetWorldChrManIns();
        if (!world)
            return 0;

        return g_Memory.Read<__int64>(world + offsetof(classes::WorldCharManImp, classes::WorldCharManImp::pPlayerInstance));
    }

    bool GetCharacterInfo(__int64 character, classes::CSCharData& info)
    {
        if (!character)
            return false;

        auto modules = g_Memory.Read<__int64>(character + offsetof(classes::CSChrIns, classes::CSChrIns::pCharacterModules));
        if (!modules)
            return false;

        auto pCharData = g_Memory.Read<__int64>(modules + offsetof(classes::CharacterModules, classes::CharacterModules::pCharData));
        if (!pCharData)
            return false;

        info = g_Memory.Read<classes::CSCharData>(pCharData);
        
        return true;
    }

    bool GetCharacterPosition(__int64 character, structs::Vector3& position)
    {
        if (!character)
            return false;

        auto modules = g_Memory.Read<__int64>(character + offsetof(classes::CSChrIns, classes::CSChrIns::pCharacterModules));
        if (!modules)
            return false;

        auto physics = g_Memory.Read<__int64>(modules + offsetof(classes::CharacterModules, classes::CharacterModules::pCharPhysics));
        if (!physics)
            return false;

        position = g_Memory.Read<structs::Vector3>(physics + offsetof(classes::CSCharPhysics, classes::CSCharPhysics::position));

        return true;
    }

    bool GetCharacterArray(__int64& first, __int64& last, int& size)
    {
        auto world = GetWorldChrManIns();
        if (!world)
            return false;
        
        first = g_Memory.Read<__int64>(world + offsetof(classes::WorldCharManImp, classes::WorldCharManImp::pArrayBegin));
        last = g_Memory.Read<__int64>(world + offsetof(classes::WorldCharManImp, classes::WorldCharManImp::pArrayEnd));
        size = (last - first) / sizeof(__int64);
        return first && last;
    }

    bool GetViewProjectionMatrix(structs::Matrix4x4& out, structs::Vector4& viewport)
    {
        auto renderMan = GetRenderManIns();
        if (!renderMan)
            return false;

        auto stageRender = g_Memory.Read<__int64>(renderMan + offsetof(classes::RenderMan, classes::RenderMan::pStageRender));
        if (!stageRender)
            return false;

        auto rendertarget = g_Memory.Read<classes::CSStageRend>(stageRender);
        if (!rendertarget.pRenderCamDesc)
            return false;

        auto renderCamDesc = g_Memory.Read<structs::RenderCamDesc>(rendertarget.pRenderCamDesc);

        out = rendertarget.ViewVolume.viewProjection;
        viewport = structs::Vector4{ 0, 0, static_cast<float>(renderCamDesc.width), static_cast<float>(renderCamDesc.height) };
        
        return true;
    }

    bool WorldToScreen(const structs::Vector3& world, const structs::Matrix4x4& viewProj, const structs::Vector4& viewport, structs::Vector2& screen)
    {
        const auto width = viewport.z;
        const auto height = viewport.w;

        if ( width <= 0.0f || height <= 0.0f )
            return false;

        const auto& m = viewProj.m;
        
        const float clipW = world.x * m[0][3] 
                            + world.y * m[1][3] 
                            + world.z * m[2][3] 
                            + m[3][3];
        
        if (clipW <= 0.0f)
            return false;

        const float clipX = world.x * m[0][0] 
                            + world.y * m[1][0] 
                            + world.z * m[2][0] 
                            + m[3][0];
        
        const float clipY = world.x * m[0][1] 
                            + world.y * m[1][1] 
                            + world.z * m[2][1] 
                            + m[3][1];

        const float x = viewport.x + ( 1.0f + clipX / clipW ) * ( width * 0.5f );
        const float y = viewport.y + ( 1.0f - clipY / clipW ) * ( height * 0.5f );

        screen = { x, y };
        
        return true;
    }
}