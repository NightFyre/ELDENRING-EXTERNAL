#pragma once

#include "ER_Classes.h"

namespace ELDENRING
{
    __int64 GetWorldChrManIns();
    __int64 GetCameraManIns();
    __int64 GetRenderManIns();
    __int64 GetLocalPlayer();
    __int64 GetLocalPlayerIns();
    bool GetCharacterInfo(__int64 character, classes::CSCharData& info);
    bool GetCharacterPosition(__int64 character, structs::Vector3& position);
    bool GetCharacterArray(__int64& first, __int64& last, int& size); // returns address pointing to the first character in the array and the size of the array
    bool GetViewProjectionMatrix(structs::Matrix4x4& out, structs::Vector4& viewport);
    bool WorldToScreen(const structs::Vector3& world, const structs::Matrix4x4& viewProj, const structs::Vector4& viewport, structs::Vector2& screen);
}