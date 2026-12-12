#pragma once

namespace ELDENRING
{

    namespace offsets
    {
        static constexpr unsigned int gWorldChrManIns = 0x3D6D018;  // 
        static constexpr unsigned int gCameraManIns = 0x3D699E8;  // 
        static constexpr unsigned int gRenderManIns = 0x3D82150;  // 
    }

    namespace enums
    {

    }

    namespace structs
    {
        using namespace enums;

	    struct Vector2
	    {
	    	float x, y;
	    	Vector2() : x(0), y(0) {}
	    	Vector2(float x, float y) : x(x), y(y) {}

	    	Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
	    	Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
	    	Vector2 operator*(const Vector2& other) const { return Vector2(x * other.x, y * other.y); }
	    	Vector2 operator/(const Vector2& other) const { return Vector2(x / other.x, y / other.y); }
	    	Vector2& operator=(const Vector2& other) { x = other.x; y = other.y; return *this; }

	    	bool IsValid() { return x == 0.f && y == 0.f; }
	    	//  float DotProduct(const Vector2& other) { return (x + other.x) + (y * other.y); }
	    	//  float MagnitudeSqr() { return DotProduct(*this); }
	    	//  float Magnitude() { return sqrt(DotProduct(*this)); }
	    	//  float Distance(const Vector2& other) { return powf(other.x - x, 2.f) + powf(other.y - y, 2.f); }
	    	//  float DistanceM(const Vector2& other) { return Distance(other) * .01f; }
	    }; //Size: 0x8
        static_assert(sizeof(Vector2) == 0x8);

	    struct Vector3
	    {
	    	float x, y, z;
	    	Vector3() : x(0), y(0), z(0) {}
	    	Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

	    	Vector3 operator+(const float scalar) const { return Vector3(x + scalar, y + scalar, z + scalar); }
	    	Vector3 operator+(const Vector3& other) const { return Vector3(x + other.x, y + other.y, z + other.z); }
	    	Vector3 operator-(const float scalar) const { return Vector3(x - scalar, y - scalar, z - scalar); }
	    	Vector3 operator-(const Vector3& other) const { return Vector3(x - other.x, y - other.y, z - other.z); }
	    	Vector3 operator*(const float scalar) const { return Vector3(x * scalar, y * scalar, z * scalar); }
	    	Vector3 operator*(const Vector3& other) const { return Vector3(x * other.x, y * other.y, z * other.z); }
	    	Vector3 operator/(const float scalar) const { return Vector3(x / scalar, y / scalar, z / scalar); }
	    	Vector3 operator/(const Vector3& other) const { return Vector3(x / other.x, y / other.y, z / other.z); }
	    	Vector3& operator=(const Vector3& other) { x = other.x; y = other.y; z = other.z; return *this; }

	    	Vector3& operator+=(const float scalar) { x += scalar; y += scalar; z += scalar; return *this; }
	    	Vector3& operator+=(const Vector3& other) { x += other.x; y += other.y; z += other.z; return *this; }
	    	Vector3& operator-=(const float scalar) { x -= scalar; y -= scalar; z -= scalar; return *this; }
	    	Vector3& operator-=(const Vector3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
	    	Vector3& operator*=(const float scalar) { x *= scalar; y *= scalar; z *= scalar; return *this; }
	    	Vector3& operator*=(const Vector3& other) { x *= other.x; y *= other.y; z *= other.z; return *this; }
	    	Vector3& operator/=(const float scalar) { x /= scalar; y /= scalar; z /= scalar; return *this; }
	    	Vector3& operator/=(const Vector3& other) { x /= other.x; y /= other.y; z /= other.z; return *this; }


	    	bool IsValid() { return x == 0.f && y == 0.f && z == 0.f; }
	    	//  float DotProduct(const Vector3& other) { return (x * other.x) + (y * other.y) + (z * other.z); }
	    	//  float MagnitudeSqr() { return DotProduct(*this); }
	    	//  float Magnitude() { return sqrt(DotProduct(*this)); }
	    	//  float Distance(const Vector3& other) { return sqrt(powf(other.x - x, 2.f) + powf(other.y - y, 2.f) + powf(z - other.z, 2.f)); }
	    	//  float DistanceM(const Vector3& other) { return Distance(other) * .01f; }
	    }; //Size: 0xC
        static_assert(sizeof(Vector3) == 0xC);

	    struct Vector4
	    {
	    	float x, y, z, w;
	    	Vector4() : x(0), y(0), z(0), w(0) {}
	    	Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

	    	Vector4 operator+(const Vector4& other) const { return Vector4(x + other.x, y + other.y, z + other.z, w + other.w); }
	    	Vector4 operator-(const Vector4& other) const { return Vector4(x - other.x, y - other.y, z - other.z, w - other.w); }
	    	Vector4 operator*(const Vector4& other) const { return Vector4(x * other.x, y * other.y, z * other.z, w * other.w); }
	    	Vector4 operator/(const Vector4& other) const { return Vector4(x / other.x, y / other.y, z / other.z, w / other.w); }
	    	Vector4& operator=(const Vector4& other) { x = other.x; y = other.y; z = other.z; w = other.w; return *this; }

	    	bool IsValid() { return x == 0.f && y == 0.f && z == 0.f && w == 0.f; }
	    }; //Size: 0x10
        static_assert(sizeof(Vector4) == 0x10);

        struct AABB
	    {
	    	Vector3 mmin;
	    	Vector3 mmax;

	    	AABB() : mmin(Vector3()), mmax(Vector3()) {}
	    	AABB(Vector3 min, Vector3 max) : mmin(min), mmax(max){}


	    	Vector3 Center() const { return (mmin + mmax) / 2; }
	    	Vector3 Size() const { return mmax - mmin; }
	    	Vector3 Extents() const { return Size() * .5f; }
	    }; //Size: 0x18
        static_assert(sizeof(AABB) == 0x18);

        struct Matrix4x4
        {
            float m[4][4]; //0x0000

            Matrix4x4 operator*(const Matrix4x4& other) const
            {
                Matrix4x4 result;
                for (int i = 0; i < 4; ++i)
                {
                    for (int j = 0; j < 4; ++j)
                    {
                        result.m[i][j] = 0;
                        for (int k = 0; k < 4; ++k)
                        {
                            result.m[i][j] += m[i][k] * other.m[k][j];
                        }
                    }
                }
                return result;
            }

            Matrix4x4 Transpose() const
            {
                Matrix4x4 result;
                for (int i = 0; i < 4; ++i)
                {
                    for (int j = 0; j < 4; ++j)
                    {
                        result.m[i][j] = m[j][i];
                    }
                }
                return result;
            }

            static Matrix4x4 Identity()
            {
                Matrix4x4 result;
                for (int i = 0; i < 4; ++i)
                {
                    for (int j = 0; j < 4; ++j)
                    {
                        result.m[i][j] = (i == j) ? 1.0f : 0.0f;
                    }
                }
                return result;
            }
        }; //Size: 0x0040
        static_assert(sizeof(Matrix4x4) == 0x40);

        struct uvalue
        {
            unsigned int value; //0x0000
            unsigned int valueMax; //0x0004
            unsigned int valueMaxBase; //0x0008
        }; //Size: 0x000C
        static_assert(sizeof(uvalue) == 0xC);

		struct GXViewVolume
		{
			char pad_0000[16]; //0x0000
			Matrix4x4 view; //0x0010
			Matrix4x4 inverseView; //0x0050
			Matrix4x4 projection; //0x0090
			Matrix4x4 viewProjection; //0x00D0
			int width; //0x0110
            int height; //0x0114
		}; //Size: 0x0118
        static_assert(sizeof(GXViewVolume) == 0x118);

		struct RenderCamDesc
		{
			Matrix4x4 CameraToWorld; //0x0000
			char pad_0040[16]; //0x0040
			float VerticalFOVRadians; //0x0050
			float NearClip; //0x0054
			float FarClip; //0x0058
            int width; //0x005C
            int height; //0x0060
			char pad_0064[8]; //0x0064
			float AspectOverride; //0x006C
		}; //Size: 0x0070
        static_assert(sizeof(RenderCamDesc) == 0x70);
    }

    namespace classes
    {
        using namespace structs;

        class WorldCharManImp
        {
        public:
        	char pad_0000[69368]; //0x0008
        	__int64 pLocalPlayer; //0x10EF8 CSLocalPlayer*
        	char pad_10F00[54792]; //0x10F00
        	__int64 pPlayerInstance; //0x1E508 CSPlayerInstance*
        	char pad_1E510[3256]; //0x1E510
        	__int64 pArrayBegin; //0x1F1C8  -- character array begin    : CSChrInstance**
        	__int64 pArrayEnd; //0x1F1D0    -- character array end      : CSChrInstance**
        }; //Size: 0x1F1D8
        static_assert(sizeof(WorldCharManImp) == 0x1F1D8);
        
	    class CameraMan
	    {
	    public:
	    	char pad_0000[8]; //0x0000
	    	__int64 pPersCamera; //0x0008 CSPersCamera*

	    }; //Size: 0x0010
        static_assert(sizeof(CameraMan) == 0x10);
        
	    class RenderMan
	    {
	    public:
	    	char pad_0000[16]; //0x0000
	    	__int64 pStageRender; //0x0010 CSStageRend*
	    }; //Size: 0x0018
        static_assert(sizeof(RenderMan) == 0x18);

	    class CSPersCamera
	    {
	    public:
	    	char pad_0000[16]; //0x0000
	    	Matrix4x4 CameraToWorld; //0x0010
	    	float VerticalFOVRadians; //0x0050
	    	float AspectRatio; //0x0054
	    	float NearClip; //0x0058
	    	float FarClip; //0x005C
	    }; //Size: 0x0060
        static_assert(sizeof(CSPersCamera) == 0x60);

	    class CSStageRend
	    {
	    public:
	    	char pad_0000[24]; //0x0000
	    	__int64 pRenderCamDesc; //0x0018 RenderCamerDesc*
	    	char pad_0020[8]; //0x0020
	    	__int64 pPersCamera; //0x0028 CSPersCamera*
	    	char pad_0030[48]; //0x0030
	    	GXViewVolume ViewVolume; //0x0060
	    }; //Size: 0x0178
        static_assert(sizeof(CSStageRend) == 0x178);

        class CSLocalPlayer
        {
        public:
            __int64 pPlayerInstance; //0x0000 CSPlayerInstance *
        	unsigned int dwFlag; //0x0008
        }; //Size: 0x000C
        //  static_assert(sizeof(CSLocalPlayer) == 0xC);

        class CSPlayerInstance
        {
        public:
        	char pad_0000[16]; //0x0000
        	__int64 pLocalPlayer; //0x0010 CSLocalPlayer*
        	char pad_0018[16]; //0x0018
        	__int64 pCharRes; //0x0028 CSChrRes*
        	char pad_0030[32]; //0x0030
        	__int64 pChrModel; //0x0050 CSChrModelIns*
        	__int64 pPlayerCtrl; //0x0058 CSPlayerCtrl*
        	char pad_0060[96]; //0x0060
        	__int64 pTargetVelocityRecorder; //0x00C0 CSTargetVelocityRecorder*
        	char pad_00C8[40]; //0x00C8
        	__int64 pPlayerInstance; //0x00F0 CSPlayerInstance*
        	char pad_00F8[128]; //0x00F8
        	__int64 pSpecialEffects; //0x0178 CSSpecialEffect*
        	char pad_0180[16]; //0x0180
        	__int64 pChrModules; //0x0190 CharacterModules*
        	char pad_0198[1000]; //0x0198
        	__int64 pPlayerGameData; //0x0580 CSPlayerGameData*
        }; //Size: 0x0588
        static_assert(sizeof(CSPlayerInstance) == 0x588);

        class CSChrIns
        {
        public:
        	char pad_0000[400]; //0x0000
        	class CharacterModules *pCharacterModules; //0x0190
        }; //Size: 0x0198
        static_assert(sizeof(CSChrIns) == 0x198);

        class CharacterModules
        {
        public:
        	__int64 pCharData; //0x0000 CSCharData*
        	char pad_0008[32]; //0x0008
        	__int64 pCharBehavior; //0x0028 CSCharBehavior*
        	char pad_0030[56]; //0x0030
        	__int64 pCharPhysics; //0x0068 CSCharPhysics*
        	__int64 pCharFall; //0x0070 CSCharFall*
        	char pad_0078[40]; //0x0078
        }; //Size: 0x00A0
        static_assert(sizeof(CharacterModules) == 0xA0);

        class CSCharData
        {
        public:
        	char pad_0000[312]; //0x0000
            uvalue health; //0x0138
        	char pad_0144[4]; //0x0144
            uvalue mana; //0x0148
            uvalue stamina; //0x0150
        }; //Size: 0x0160
        static_assert(sizeof(CSCharData) == 0x160);

        class CSCharPhysics
        {
        public:
        	char pad_0000[112]; //0x0000
        	structs::Vector3 position; //0x0070
        	float scale; //0x007C
        }; //Size: 0x80
        static_assert(sizeof(CSCharPhysics) == 0x80);
    }
}