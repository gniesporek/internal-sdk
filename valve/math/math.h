#pragma once
#include "../vectors/vectors.h"

#include "../classes/classes.h"

class C_BaseEntity;
class C_CSWeapon;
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
	static void AngleVectors(const Vector3D& angles, Vector3D* forward, Vector3D* right, Vector3D* up);
};