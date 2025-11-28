#define NOMINMAX
#pragma once
#include "renderer.h"
#include "collision_common.h"

class AABB ;
class Point;
class Sphere;
class Capsule;

class Collision 
{
public:
	virtual bool isOverlap(const AABB& aabb) const = 0;
	virtual bool isOverlap(const Point& point) const = 0;
	virtual bool isOverlap(const Sphere& Sphere) const = 0;
	virtual bool isOverlap(const Capsule& capsule) const = 0;

	virtual ShapeType GetType() const = 0;
	virtual AABB GetBroadAABB() const = 0;

	const ColliderMeta& GetMeta() const { return m_meta; };
	void SetLayer(uint8_t l) { m_meta.layer = l; };
	void SetTrigger(bool t) { m_meta.isTrigger = t; };

	void* userPtr = nullptr;

protected:
	ColliderMeta m_meta;

};

class AABB :public Collision 
{
private:
	XMFLOAT3 m_min = { 0.0f,0.0f,0.0f };
	XMFLOAT3 m_max = { 0.0f,0.0f,0.0f };
	XMFLOAT3 m_center = { 0.0f,0.0f,0.0f };

public:
	AABB() = default;
	AABB(const XMFLOAT3& 
		, const XMFLOAT3& max);

	const XMFLOAT3& GetMin() const {return m_min;}
	const XMFLOAT3& GetMax() const {return m_max;}
	const XMFLOAT3& GetCenter() const {return m_center;}

	void SetMaxY(float y) { m_max.y = y; m_center.y = m_min.y + (m_max.y - m_min.y) * 0.5f; }
	void SetMinY(float y) { m_min.y = y; }

	AABB Translation(const XMVECTOR& move)const;

	bool isOverlap(const AABB& aabb) const override;
	bool isOverlap(const Point& point) const override;
	bool isOverlap(const Sphere& sphere) const override { return false; }
	bool isOverlap(const Capsule& capsule) const override { return false; }

	ShapeType GetType() const override { return ShapeType::AABB; }
	AABB GetBroadAABB() const override { return *this; }


};

class Point :public Collision
{
private:
	XMFLOAT3 m_Position = { 0.0f,0.0f,0.0f };

public:
	Point() = default;
	Point(const XMFLOAT3& position) :m_Position(position) {}

	void SetPosition(const XMFLOAT3& position) {m_Position = position;}
	const XMFLOAT3& GetPosition() const { return m_Position; }

	bool isOverlap(const AABB& aabb)const override {return aabb.isOverlap(*this);}

	bool isOverlap(const Point& point)const override {return false;}
	bool isOverlap(const Capsule& capsule)const override { return false; }

	ShapeType GetType() const override { return ShapeType::Point; }

	AABB GetBroadAABB() const override {
		AABB box;
		box.SetMinY(m_Position.y);
		box.SetMaxY(m_Position.y);
		// XZ 分量也设成点
		XMFLOAT3 min = m_Position;
		XMFLOAT3 max = m_Position;
		box = AABB(min, max);
		return box;
	}
};

class Sphere :public Collision
{
private:
	XMFLOAT3 m_Center = { 0.0f,0.0f,0.0f };
	float m_Radius = 1.0f;

public:

	Sphere()= default;
	Sphere(const XMFLOAT3& center, float radius)
		:m_Center(center), m_Radius(radius) {};
	Sphere Translation(const XMVECTOR& move)const;

	XMFLOAT3 GetCenter() const { return m_Center; }
	float GetRadius() const { return m_Radius; }

    bool isOverlap(const AABB& aabb)const override { return false; }
	bool isOverlap(const Point& point)const override;
	bool isOverlap(const Sphere& sphere)const override;
	bool isOverlap(const Capsule& capsule)const override;

	ShapeType GetType() const override { return ShapeType::Sphere; }

	AABB GetBroadAABB() const override {
		XMFLOAT3 min = { m_Center.x - m_Radius,
						 m_Center.y - m_Radius,
						 m_Center.z - m_Radius };
		XMFLOAT3 max = { m_Center.x + m_Radius,
						 m_Center.y + m_Radius,
						 m_Center.z + m_Radius };
		return AABB(min, max);
	}

};

class Capsule :public Collision 
{
private:
	float m_HalfHeight = 1.0f;
	float m_Radius = 1.0f;
	XMFLOAT3 m_Center = { 0.0f,0.0f,0.0f };
public:
	Capsule() = default;
	Capsule(const XMFLOAT3& position, float height, float radius)
		:m_Center(position), m_HalfHeight(height), m_Radius(radius) {};
	
	bool isOverlap(const AABB& aabb)const override { return false; }
	bool isOverlap(const Point& point)const override { return false; }
	bool isOverlap(const Sphere& sphere)const override;
	bool isOverlap(const Capsule& capsule)const override { return false; }

	ShapeType GetType() const override { return ShapeType::Capsule; }

	AABB GetBroadAABB() const override {
		XMFLOAT3 min = { m_Center.x - m_Radius,
						 m_Center.y - (m_HalfHeight + m_Radius),
						 m_Center.z - m_Radius };
		XMFLOAT3 max = { m_Center.x + m_Radius,
						 m_Center.y + (m_HalfHeight + m_Radius),
						 m_Center.z + m_Radius };
		return AABB(min, max);
	}

};