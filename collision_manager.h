// collision_manager.h
#pragma once
#include "collision.h"
#include "collision_common.h"
#include "collide_predicates.h"
#include <unordered_map>

struct PairKey { uint32_t a, b; };
inline uint64_t MakeKey(uint32_t i, uint32_t j) {
    uint32_t a = std::min(i, j), b = std::max(i, j);
    return (uint64_t(a) << 32) | uint64_t(b);
}

class CollisionManager
{
public:
    static constexpr int kMaxLayers = 32;

    struct Entry {
        uint32_t id;
        Collision* col;
        ICollisionListener* listener; // 可为 nullptr
    };

    bool layerMatrix[kMaxLayers][kMaxLayers] = {}; // 层碰撞表

    uint32_t Register(Collision* c, ICollisionListener* l = nullptr) {
        uint32_t id = ++m_nextId;
        m_entries.push_back({ id, c, l });
        return id;
    }
    void Unregister(uint32_t id) {
        m_entries.erase(std::remove_if(m_entries.begin(), m_entries.end(),
            [&](const Entry& e) { return e.id == id; }), m_entries.end());
    }

    void SetLayerCollision(uint8_t la, uint8_t lb, bool enable) {
        layerMatrix[la][lb] = layerMatrix[lb][la] = enable;
    }

    // 主循环：生成接触并分发回调
    void Step() {
        std::unordered_set<uint64_t> alive;
        m_contacts.clear();

        const size_t n = m_entries.size();
        for (size_t i = 0; i < n; i++) {
            for (size_t j = i + 1; j < n; j++) {
                auto& Ei = m_entries[i];
                auto& Ej = m_entries[j];
                auto* A = Ei.col; auto* B = Ej.col;
                const auto& ma = A->GetMeta();
                const auto& mb = B->GetMeta();
                if (!layerMatrix[ma.layer][mb.layer]) continue;

                // Broad phase
                if (!Contact_AABB_AABB(A->GetBroadAABB(), B->GetBroadAABB()).hit) continue;

                // Narrow phase + Contact
                Contact c = ComputeContact(*A, *B);
                if (!c.hit) continue;

                uint64_t key = MakeKey(Ei.id, Ej.id);
                alive.insert(key);
                m_contacts.push_back(c);

                bool first = (m_prevPairs.find(key) == m_prevPairs.end());
                if (first) {
                    if (Ei.listener) Ei.listener->OnCollisionEnter(c);
                    // 反向法线给 B（可按需求复制并翻转 normal）
                    Contact cb = c; std::swap(cb.a, cb.b); cb.normal = cb.normal * -1.0f;
                    if (Ej.listener) Ej.listener->OnCollisionEnter(cb);
                }
                else {
                    if (Ei.listener) Ei.listener->OnCollisionStay(c);
                    Contact cb = c; std::swap(cb.a, cb.b); cb.normal = cb.normal * -1.0f;
                    if (Ej.listener) Ej.listener->OnCollisionStay(cb);
                }
            }
        }

        // Exit
        for (auto k : m_prevPairs) {
            if (alive.find(k) == alive.end()) {
                // 逆引 id → entry（小数据量下线性找即可）
                uint32_t id0 = uint32_t(k >> 32), id1 = uint32_t(k & 0xffffffff);
                Entry* e0 = nullptr, * e1 = nullptr;
                for (auto& e : m_entries) { if (e.id == id0) e0 = &e; else if (e.id == id1) e1 = &e; }
                if (e0 && e1) {
                    Contact c; c.a = e0->col; c.b = e1->col; // Exit 无接触点也可简化
                    if (e0->listener) e0->listener->OnCollisionExit(c);
                    Contact cb = c; std::swap(cb.a, cb.b);
                    if (e1->listener) e1->listener->OnCollisionExit(cb);
                }
            }
        }
        m_prevPairs = std::move(alive);
    }

    const std::vector<Contact>& GetContacts() const { return m_contacts; }

private:
    // 调度到对应的几何函数，并保证法线从 A 指向 B
    static Contact ComputeContact(const Collision& a, const Collision& b) {
        const ShapeType ta = a.GetType();
        const ShapeType tb = b.GetType();

        // AABB–AABB
        if (ta == ShapeType::AABB && tb == ShapeType::AABB)
            return Contact_AABB_AABB(static_cast<const AABB&>(a), static_cast<const AABB&>(b));

        // AABB–Point
        if (ta == ShapeType::AABB && tb == ShapeType::Point)
            return Contact_AABB_Point(static_cast<const AABB&>(a), static_cast<const Point&>(b));
        if (ta == ShapeType::Point && tb == ShapeType::AABB) {
            auto c = Contact_AABB_Point(static_cast<const AABB&>(b), static_cast<const Point&>(a));
            if (c.hit) { std::swap(c.a, c.b); c.normal = c.normal * -1.0f; }
            return c;
        }

        // Sphere–Sphere
        if (ta == ShapeType::Sphere && tb == ShapeType::Sphere)
            return Contact_Sphere_Sphere(static_cast<const Sphere&>(a), static_cast<const Sphere&>(b));

        // Sphere–Point
        if (ta == ShapeType::Sphere && tb == ShapeType::Point) {
            // 用 Sphere–Point：点在球内则法线从球指向点
            // 这里可重用 Sphere–AABB/Point 的逻辑自行实现
            Sphere s = static_cast<const Sphere&>(a);
            Point  p = static_cast<const Point&>(b);
            XMFLOAT3 d = p.GetPosition() - s.GetCenter();
            float d2 = LenSq(d); float r = s.GetRadius();
            if (d2 > r * r) return {};
            float dlen = std::sqrt(std::max(d2, 1e-8f));
            Contact c; c.a = (Collision*)&a; c.b = (Collision*)&b;
            c.normal = (dlen > 1e-6f) ? XMFLOAT3{ d.x / dlen, d.y / dlen, d.z / dlen } : XMFLOAT3{ 0,1,0 };
            c.penetration = r - dlen; c.point = s.GetCenter() + c.normal * r; c.hit = true;
            return c;
        }
        if (ta == ShapeType::Point && tb == ShapeType::Sphere) {
            auto c = ComputeContact(b, a); // 复用并翻转
            if (c.hit) { std::swap(c.a, c.b); c.normal = c.normal * -1.0f; }
            return c;
        }

        // Sphere–AABB
        if (ta == ShapeType::Sphere && tb == ShapeType::AABB)
            return Contact_Sphere_AABB(static_cast<const Sphere&>(a), static_cast<const AABB&>(b));
        if (ta == ShapeType::AABB && tb == ShapeType::Sphere) {
            auto c = Contact_Sphere_AABB(static_cast<const Sphere&>(b), static_cast<const AABB&>(a));
            if (c.hit) { std::swap(c.a, c.b); c.normal = c.normal * -1.0f; }
            return c;
        }

        // Capsule–Sphere
        if (ta == ShapeType::Capsule && tb == ShapeType::Sphere)
            return Contact_Capsule_Sphere(static_cast<const Capsule&>(a), static_cast<const Sphere&>(b));
        if (ta == ShapeType::Sphere && tb == ShapeType::Capsule) {
            auto c = Contact_Capsule_Sphere(static_cast<const Capsule&>(b), static_cast<const Sphere&>(a));
            if (c.hit) { std::swap(c.a, c.b); c.normal = c.normal * -1.0f; }
            return c;
        }

        // TODO: Capsule–AABB, Capsule–Capsule ... 按需补充
        return {};
    }

    std::vector<Entry> m_entries;
    std::unordered_set<uint64_t> m_prevPairs;
    std::vector<Contact> m_contacts;
    uint32_t m_nextId = 0;
};
