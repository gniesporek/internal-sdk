#include "math.h"

#include "../../core/utils/utils.h"
#include "../../ext/imgui/imgui.h"

#include "../structs/c_user_cmd.h"

int Math::CalculateSegments(float radius)
{
    int segments = static_cast<int>(radius * 2); 

    const int minSegments = 16;

    const int maxSegments = 128; // max 128 dla performance

    if (segments < minSegments) segments = minSegments; 
    if (segments > maxSegments) segments = maxSegments;

    return segments;
}

bool Math::WorldToScreen(const Vector3D& worldPos, Vector2D& screenPos)
{
    static float(*ViewMatrix)[4][4] = reinterpret_cast<float(*)[4][4]>(Utils::Memory::RelativeAddress(Utils::Memory::SignatureScan("client.dll", "48 8D 0D ? ? ? ? 48 89 44 24 ? 48 89 4C 24 ? 4C 8D 0D"), 3, 7));

    if (!ViewMatrix)
        return false;

    const float w = (*ViewMatrix)[3][0] * worldPos.x + (*ViewMatrix)[3][1] * worldPos.y + (*ViewMatrix)[3][2] * worldPos.z + (*ViewMatrix)[3][3];
    if (w < 0.001f)
        return false;

    screenPos.x = ImGui::GetIO().DisplaySize.x * 0.5f;
    screenPos.y = ImGui::GetIO().DisplaySize.y * 0.5f;

    screenPos.x *= 1.0f + (((*ViewMatrix)[0][0] * worldPos.x + (*ViewMatrix)[0][1] * worldPos.y + (*ViewMatrix)[0][2] * worldPos.z + (*ViewMatrix)[0][3])) / w;
    screenPos.y *= 1.0f - (((*ViewMatrix)[1][0] * worldPos.x + (*ViewMatrix)[1][1] * worldPos.y + (*ViewMatrix)[1][2] * worldPos.z + (*ViewMatrix)[1][3])) / w;

    return true;
}

bool Math::CalculateBoundingBox(C_BaseEntity* pEntity, BoundingBox& bbox, bool compute = false)
{
    Vector3D mins, maxs;

    // source 2 uses weird calcs for players/entities at map for player we do not use compute for rest we use
    if (compute) {
        if (!pEntity->ComputeHitboxSurroundingBox(&mins, &maxs))
            return false;
    }
    else {
        mins = pEntity->GetCollisionProperty()->GetMins() + pEntity->GetSceneNode()->GetAbsOrigin();
        maxs = pEntity->GetCollisionProperty()->GetMaxs() + pEntity->GetSceneNode()->GetAbsOrigin();
    }

    // basic 8 points math from source 1 nothing else
    Vector3D worldPoints[8] = 
    {
         {mins.x, mins.y, mins.z}, {mins.x, maxs.y, mins.z}, {maxs.x, maxs.y, mins.z}, {maxs.x, mins.y, mins.z},
         {maxs.x, maxs.y, maxs.z}, {mins.x, maxs.y, maxs.z}, {mins.x, mins.y, maxs.z}, {maxs.x, mins.y, maxs.z}
    };

    Vector2D screenPoints[8];

    for (int i = 0; i < 8; ++i)
        if (!WorldToScreen(worldPoints[i], screenPoints[i]))
            return false;

    int left = screenPoints[0].x, right = left;
    int top = screenPoints[0].y, bottom = top;

    for (int i = 1; i < 8; ++i) {
        left = min(left, screenPoints[i].x);
        top = min(top, screenPoints[i].y);
        right = max(right, screenPoints[i].x);
        bottom = max(bottom, screenPoints[i].y);
    }

    bbox.x = left;
    bbox.y = top;
    bbox.w = right - left;
    bbox.h = bottom - top;

    return true;
}

void Math::VectorTransform(const Vector3D& in, const Matrix3x4_t& matrix, Vector3D& out)
{
    out.x = in.x * matrix.data[0][0] + in.y * matrix.data[0][1] + in.z * matrix.data[0][2] + matrix.data[0][3];
    out.y = in.x * matrix.data[1][0] + in.y * matrix.data[1][1] + in.z * matrix.data[1][2] + matrix.data[1][3];
    out.z = in.x * matrix.data[2][0] + in.y * matrix.data[2][1] + in.z * matrix.data[2][2] + matrix.data[2][3];
}

Vector3D Math::CalculateAngle(const Vector3D& source, const Vector3D& destination)
{
    Vector3D qAngles;

    Vector3D delta = destination - source;

    double hyp = sqrtf(delta.x * delta.x + delta.y * delta.y);

    qAngles.x = (float)(atan2f(-delta.z, hyp)) * 57.295779513082f;
    qAngles.y = (float)(atan2f(delta.y, delta.x)) * 57.295779513082f;
    qAngles.z = 0.f;

    qAngles.Normalize();

    return qAngles;
}

Vector2D Math::PredictSpread(int weaponIndex, C_CSWeapon* pWeapon, int nRandomSeed, float flInAccuracy, float flSpread)
{
    typedef void(__thiscall* PredictSpread_t)(int16_t, int, int, std::uint32_t, float, float, float, float*, float*);
    static auto PredictSpread = (PredictSpread_t)Utils::Memory::SignatureScan("client.dll", "48 8B C4 48 89 58 18 48 89 68 20 89 50 10");

    Vector2D Spread;

    PredictSpread(weaponIndex, 1, 0, nRandomSeed, flInAccuracy, flSpread, pWeapon->GetRecoilIndex(), &Spread.x, &Spread.y);

    return Spread;
}

Vector3D Math::CalculateSpread(int Seed, float Inaccuracy, float Spread)
{
    float r1, r2, r3, r4, s1, c1, s2, c2;

    static CUniformRandomStream uniform_random_stream;

    uniform_random_stream.SetSeed((Seed & 0xff) + 1);

    r1 = uniform_random_stream.RandomFloat(0.f, 1.f);
    r2 = uniform_random_stream.RandomFloat(0.f, (float)M_PI * 2.f);

    r3 = uniform_random_stream.RandomFloat(0.f, 1.f);
    r4 = uniform_random_stream.RandomFloat(0.f, (float)M_PI * 2.f);

    c1 = std::cos(r2);
    c2 = std::cos(r4);
    s1 = std::sin(r2);
    s2 = std::sin(r4);

    return { (c1 * (r1 * Inaccuracy)) + (c2 * (r3 * Spread)), (s1 * (r1 * Inaccuracy)) + (s2 * (r3 * Spread)),0.f };
}

// valve sdk
void Math::AngleVectors(const Vector3D& angles, Vector3D* forward, Vector3D* right, Vector3D* up)
{
    float pitch = angles.x * (3.14159265358979323846f / 180.0f);
    float yaw = angles.y * (3.14159265358979323846f / 180.0f);
    float roll = angles.z * (3.14159265358979323846f / 180.0f);

    float sp = sinf(pitch);
    float cp = cosf(pitch);
    float sy = sinf(yaw);
    float cy = cosf(yaw);
    float sr = sinf(roll);
    float cr = cosf(roll);

    if (forward)
    {
        forward->x = cp * cy;
        forward->y = cp * sy;
        forward->z = -sp;
    }

    if (right)
    {
        right->x = -1 * sr * sp * cy + -1 * cr * -sy;
        right->y = -1 * sr * sp * sy + -1 * cr * cy;
        right->z = -1 * sr * cp;
    }

    if (up)
    {
        up->x = cr * sp * cy + -sr * -sy;
        up->y = cr * sp * sy + -sr * cy;
        up->z = cr * cp;
    }
}

void Math::AngleVectors(const Vector3D& angles, Vector3D& forward)
{
    const float pitch = DEG2RAD(angles.x);
    const float yaw = DEG2RAD(angles.y);

    const float sp = sinf(pitch);
    const float cp = cosf(pitch);
    const float sy = sinf(yaw);
    const float cy = cosf(yaw);

    forward.x = cp * cy;
    forward.y = cp * sy;
    forward.z = -sp;
}

void Math::MovementCorrection(CUserCmd* cmd, float oldYaw, float newYaw)
{
    if (!cmd || !cmd->CSGOUserCmd.BaseUserCmd)
        return;

    const float delta = DEG2RAD(Math::NormalizeYaw(newYaw - oldYaw));

    const float oldForward = cmd->CSGOUserCmd.BaseUserCmd->ForwardMove;
    const float oldSide = cmd->CSGOUserCmd.BaseUserCmd->SideMove;

    cmd->CSGOUserCmd.BaseUserCmd->ForwardMove = std::cos(delta) * oldForward + std::sin(delta) * oldSide;
    cmd->CSGOUserCmd.BaseUserCmd->SetBits(BASE_BITS_FORWARDMOVE);
    cmd->CSGOUserCmd.BaseUserCmd->SideMove = -std::sin(delta) * oldForward + std::cos(delta) * oldSide;
    cmd->CSGOUserCmd.BaseUserCmd->SetBits(BASE_BITS_LEFTMOVE);

    cmd->CorrectButtons();
}

float Math::DEG2RAD(float deg)
{
	return  deg * (3.14159265358979323846f / 180.0f);
}

float Math::RAD2DEG(float rad)
{
	return  rad * (180.0f / 3.14159265358979323846f);
}


Vector3D Math::ToAngles(const Vector3D& angle)
{
    return Vector3D(Math::RAD2DEG(atan2(-angle.z, sqrt(angle.x * angle.x + angle.y * angle.y))), Math::RAD2DEG(atan2(angle.y, angle.x)), 0.f);
}

Vector3D Math::FromAngle(const Vector3D& angle)
{
    return Vector3D(std::cos(Math::DEG2RAD(angle.x)) * std::cos(Math::DEG2RAD(angle.y)), std::cos(Math::DEG2RAD(angle.x)) * std::sin(Math::DEG2RAD(angle.y)), -std::sin(Math::DEG2RAD(angle.x)));
}

float Math::NormalizeYaw(float yaw)
{
    while (yaw > 180.f) yaw -= 360.f;
    while (yaw < -180.f) yaw += 360.f;
    return yaw;
}
