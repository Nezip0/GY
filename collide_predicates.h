// collide_predicates.h
#pragma once
#include "collision.h"
#include "collision_common.h"

// ---------- AABB vs AABB ----------
inline Contact Contact_AABB_AABB(const AABB& A, const AABB& B) {
    Contact c; c.a = (Collision*)&A; c.b = (Collision*)&B;
    const auto& amin = A.GetMin(); const auto& amax = A.GetMax();
    const auto& bmin = B.GetMin(); const auto& bmax = B.GetMax();

    if (!(amin.x <= bmax.x && amax.x >= bmin.x &&
        amin.y <= bmax.y && amax.y >= bmin.y &&
        amin.z <= bmax.z && amax.z >= bmin.z)) return c;

    // 计算分离轴上的最小穿透量，并确定法线
    float dx1 = bmax.x - amin.x; // B 在 A 左边的推入
    float dx2 = amax.x - bmin.x; // B 在 A 右边的推入
    float dy1 = bmax.y - amin.y;
    float dy2 = amax.y - bmin.y;
    float dz1 = bmax.z - amin.z;
    float dz2 = amax.z - bmin.z;

    float px = std::min(dx1, dx2);
    float py = std::min(dy1, dy2);
    float pz = std::min(dz1, dz2);

    // 选最小穿透轴
    if (px < py && px < pz) {
        c.normal = (dx1 < dx2) ? XMFLOAT3{ -1,0,0 } : XMFLOAT3{ 1,0,0 };
        c.penetration = px;
    }
    else if (py < pz) {
        c.normal = (dy1 < dy2) ? XMFLOAT3{ 0,-1,0 } : XMFLOAT3{ 0,1,0 };
        c.penetration = py;
    }
    else {
        c.normal = (dz1 < dz2) ? XMFLOAT3{ 0,0,-1 } : XMFLOAT3{ 0,0,1 };
        c.penetration = pz;
    }
    // 接触点：用两个盒中心沿法线在 A 表面取一个简易点（演出/反弹足够）
    XMFLOAT3 ca = A.GetCenter();
    c.point = ca; // 简化：以 A 中心作为解算基点（够用，若要更精确可做面-面夹取）
    c.hit = true;
    return c;
}

// ---------- AABB vs Point ----------
inline Contact Contact_AABB_Point(const AABB& A, const Point& P) {
    Contact c; c.a = (Collision*)&A; c.b = (Collision*)&P;
    const auto& min = A.GetMin(); const auto& max = A.GetMax();
    const auto& p = P.GetPosition();
    if (!(p.x >= min.x && p.x <= max.x &&
        p.y >= min.y && p.y <= max.y &&
        p.z >= min.z && p.z <= max.z)) return c;

    // 法线：指向哪个面更近（取最近分量）
    float dx = std::min(p.x - min.x, max.x - p.x);
    float dy = std::min(p.y - min.y, max.y - p.y);
    float dz = std::min(p.z - min.z, max.z - p.z);
    if (dx < dy && dx < dz) c.normal = (p.x - (min.x + max.x) * 0.5f < 0) ? XMFLOAT3{ -1,0,0 } : XMFLOAT3{ 1,0,0 };
    else if (dy < dz)       c.normal = (p.y - (min.y + max.y) * 0.5f < 0) ? XMFLOAT3{ 0,-1,0 } : XMFLOAT3{ 0,1,0 };
    else                    c.normal = (p.z - (min.z + max.z) * 0.5f < 0) ? XMFLOAT3{ 0,0,-1 } : XMFLOAT3{ 0,0,1 };
    c.point = p; c.penetration = std::min({ dx,dy,dz }); c.hit = true;
    return c;
}

// ---------- Sphere vs Sphere ----------
inline Contact Contact_Sphere_Sphere(const Sphere& A, const Sphere& B) {
    Contact c; c.a = (Collision*)&A; c.b = (Collision*)&B;
    const auto ca = A.GetCenter(), cb = B.GetCenter();
    const float ra = A.GetRadius(), rb = B.GetRadius();
    const auto d = cb - ca;
    const float dist = Len(d);
    const float rsum = ra + rb;
    if (dist >= rsum) return c;

    XMFLOAT3 n = (dist > 1e-6f) ? XMFLOAT3{ d.x / dist, d.y / dist, d.z / dist } : XMFLOAT3{ 0,1,0 };
    c.normal = n;                 // 从 A 指向 B
    c.penetration = rsum - dist;  // 穿透深度
    // 首次接触点（静态近似）：落在 A 表面朝向 B 的点
    c.point = ca + n * ra;
    c.hit = true;
    return c;
}

// ---------- Sphere vs AABB ----------
inline Contact Contact_Sphere_AABB(const Sphere& S, const AABB& A) {
    Contact c; c.a = (Collision*)&S; c.b = (Collision*)&A;
    const auto sc = S.GetCenter();
    const auto& mn = A.GetMin(); const auto& mx = A.GetMax();
    const float cx = Clamp(sc.x, mn.x, mx.x);
    const float cy = Clamp(sc.y, mn.y, mx.y);
    const float cz = Clamp(sc.z, mn.z, mx.z);
    const XMFLOAT3 q{ cx, cy, cz };           // 盒子上的最近点
    const auto v = q - sc;
    const float d2 = LenSq(v);
    const float r = S.GetRadius();
    if (d2 > r * r) return c;

    float d = std::sqrt(std::max(d2, 1e-8f));
    XMFLOAT3 n = (d > 1e-6f) ? XMFLOAT3{ -v.x / d, -v.y / d, -v.z / d } : XMFLOAT3{ 0,1,0 };
    c.normal = n;                 // 从 A(=Sphere) 指向 B(=AABB)，这里我们定义 a=S, b=A
    c.penetration = r - d;
    c.point = sc + n * r;         // 球面首次接触点
    c.hit = true;
    return c;
}

// ---------- Capsule(Y 轴) vs Sphere ----------
inline Contact Contact_Capsule_Sphere(const Capsule& C, const Sphere& S) {
    Contact c; c.a = (Collision*)&C; c.b = (Collision*)&S;
    const auto cc = C.GetCenter(); const float hh = C.GetHalfHeight(); const float cr = C.GetRadius();
    XMFLOAT3 a{ cc.x, cc.y - hh, cc.z }, b{ cc.x, cc.y + hh, cc.z };
    const auto p = S.GetCenter();  const float sr = S.GetRadius();

    const auto ab = b - a;
    const auto ap = p - a;
    float t = 0.0f; float abLenSq = LenSq(ab);
    if (abLenSq > 1e-8f) t = Clamp(Dot(ap, ab) / abLenSq, 0.0f, 1.0f);
    XMFLOAT3 closest{ a.x + ab.x * t, a.y + ab.y * t, a.z + ab.z * t }; // 轴线上最近点
    auto  v = p - closest;
    float d2 = LenSq(v);
    float R = sr + cr;
    if (d2 > R * R) return c;

    float d = std::sqrt(std::max(d2, 1e-8f));
    XMFLOAT3 n = (d > 1e-6f) ? XMFLOAT3{ v.x / d, v.y / d, v.z / d } : XMFLOAT3{ 0,1,0 };
    c.normal = n;                   // 从 A(=Capsule) 指向 B(=Sphere)：注意我们定义 a=C, b=S
    c.penetration = R - d;
    // 首次接触点：取胶囊壳面上朝向球心的点
    XMFLOAT3 shell = closest + n * cr;
    c.point = shell;
    c.hit = true;
    return c;
}
