#pragma once
#include <cstdint>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cmath>
#include <limits>
#include "renderer.h" // XMFLOAT3

class Collision;
enum class ShapeType : uint8_t { AABB, Point, Sphere, Capsule };

struct ColliderMeta 
{
    uint8_t layer = 0;
    bool isTrigger = false;
};

inline XMFLOAT3 operator+(const XMFLOAT3& a, const XMFLOAT3& b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
inline XMFLOAT3 operator-(const XMFLOAT3& a, const XMFLOAT3& b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
inline XMFLOAT3 operator*(const XMFLOAT3& a, float s) { return { a.x * s, a.y * s, a.z * s }; }
inline float    Dot(const XMFLOAT3& a, const XMFLOAT3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float    LenSq(const XMFLOAT3& v) { return Dot(v, v); }
inline float    Len(const XMFLOAT3& v) { return std::sqrt(LenSq(v)); }
inline XMFLOAT3 Normalize(const XMFLOAT3& v) {
    float l = Len(v); if (l < 1e-8f) return { 0,1,0 }; return { v.x / l, v.y / l, v.z / l };
}
inline float Clamp(float v, float lo, float hi) { return std::max(lo, std::min(v, hi)); }


struct Contact 
{
    bool hit = false;
    XMFLOAT3 point{ 0,0,0 };       // 接触点（A表面上的点）
    XMFLOAT3 normal{ 0,1,0 };      // 从 A 指向 B 的法线
    float penetration = 0.0f;    // 重叠深度（>0 表示重叠）
    Collision* a = nullptr;
    Collision* b = nullptr;
};

struct ICollisionListener {
    virtual ~ICollisionListener() = default;
    virtual void OnCollisionEnter(const Contact& c) {}
    virtual void OnCollisionStay(const Contact& c) {}
    virtual void OnCollisionExit(const Contact& c) {}
};
