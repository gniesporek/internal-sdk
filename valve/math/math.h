#pragma once
#include "../vectors/vectors.h"

#include "../classes/classes.h"

class CUserCmd;
class C_BaseEntity;
class C_CSWeapon;


#define M_RADPI		57.295779513082f
#define M_PI		3.14159265358979323846f

#define DEG_TO_RAD (3.1415926535f / 180.0f)
#define RAD_TO_DEG (180.0f / 3.1415926535f)

class BoundingBox {
public:
	int x, y, w, h;
	BoundingBox() = default;
	BoundingBox(const int x,const int y,const int w,const int h) : x(x), y(y), w(w), h(h) {}
};

class Math {
public:
	static int CalculateSegments(float radius);
	static bool WorldToScreen(const Vector3D& worldPos, Vector2D& screenPos);
	static bool CalculateBoundingBox(C_BaseEntity* pEntity, BoundingBox& bbox, bool compute);
	static void VectorTransform(const Vector3D& in, const Matrix3x4_t& matrix, Vector3D& out);
	static Vector3D CalculateAngle(const Vector3D& source, const Vector3D& destination);
	static Vector2D PredictSpread(int weaponIndex, C_CSWeapon* pWeapon, int nRandomSeed, float flInAccuracy, float flSpread);
	static Vector3D CalculateSpread(int Seed, float Inaccuracy, float Spread);
	static void AngleVectors(const Vector3D& angles, Vector3D* forward, Vector3D* right, Vector3D* up);
	static void AngleVectors(const Vector3D& angles, Vector3D& forward);
	static void MovementCorrection(CUserCmd* cmd, float oldYaw, float newYaw);
	static float DEG2RAD(float deg);
	static float RAD2DEG(float rad);
	static Vector3D ToAngles(const Vector3D& angle);
	static Vector3D FromAngle(const Vector3D& angle);
	static float NormalizeYaw(float yaw);
};