#include "collision.h"
#include "billboard.h"

static XMFLOAT4 debugColor = { 1.0f, 1.0f, 0.0f, 1.0f }; // ��ɫ

AABB::AABB(const XMFLOAT3& min, const XMFLOAT3& max)
	:m_min(min), m_max(max)
{
	/*
	m_center.x = min.x + (max.x - min.x) * 0.5f;
	m_center.y = min.y + (max.y - min.y) * 0.5f;
	m_center.z = min.z + (max.z - min.z) * 0.5f;
	*/
	m_center.x = (max.x + min.x) * 0.5f;
	m_center.y = (max.y + min.y) * 0.5f;
	m_center.z = (max.z + min.z) * 0.5f;
}

AABB AABB::Translation(const XMVECTOR& move) const
{

	AABB aabb;
    XMStoreFloat3(&aabb.m_min, XMLoadFloat3(&m_min) + move);
    XMStoreFloat3(&aabb.m_max, XMLoadFloat3(&m_max) + move);
    XMStoreFloat3(&aabb.m_center, XMLoadFloat3(&m_center) + move);
	return aabb;
}

bool AABB::isOverlap(const AABB& aabb) const
{
	return m_min.x <= aabb.m_max.x
		&& m_max.x >= aabb.m_min.x
		&& m_min.y <= aabb.m_max.y
		&& m_max.y >= aabb.m_min.y
		&& m_min.z <= aabb.m_max.z
		&& m_max.z >= aabb.m_min.z;


}
bool AABB::isOverlap(const Point& point)const
{
	return m_min.x <= point.GetPosition().x
		&& m_max.x >= point.GetPosition().x
		&& m_min.y <= point.GetPosition().y
		&& m_max.y >= point.GetPosition().y
		&& m_min.z <= point.GetPosition().z
		&& m_max.z >= point.GetPosition().z;
}


Sphere Sphere::Translation(const XMVECTOR& move) const
{
	XMFLOAT3 center;
	XMStoreFloat3(&center, XMLoadFloat3(&m_Center) + move);
	return{ center,m_Radius };
}

bool Sphere::isOverlap(const Point& point) const
{
	XMVECTOR v = XMLoadFloat3(&point.GetPosition()) - XMLoadFloat3(&m_Center);

	return false;

}

bool Sphere::isOverlap(const Sphere& sphere) const
{
	float r = GetRadius() + sphere.GetRadius();
	XMFLOAT3 center = GetCenter();
	XMFLOAT3 other = sphere.GetCenter();
	XMVECTOR ca = XMLoadFloat3(&center);
	XMVECTOR cb = XMLoadFloat3(&other);

	return XMVectorGetX(XMVector3LengthSq(ca - cb)) <= r * r;
}

bool Sphere::isOverlap(const Capsule& capsule) const
{
	return capsule.isOverlap(*this);
}




bool Capsule::isOverlap(const Sphere& sphere) const
{
	if (sphere.GetCenter().y > m_Center.y + m_HalfHeight)
	{
		return Sphere{{m_Center.x,m_Center.y + m_HalfHeight,m_Center.z},m_Radius}.isOverlap(sphere);
	}
	else if (sphere.GetCenter().y < m_Center.y - m_HalfHeight)
	{
		return Sphere{ {m_Center.x,m_Center.y - m_HalfHeight,m_Center.z},m_Radius }.isOverlap(sphere);
	}
	
	float cx = m_Center.x - sphere.GetCenter().x;
	float cz = m_Center.z - sphere.GetCenter().z;
	float r = m_Radius + sphere.GetRadius();

	return cx * cx + cz * cz <= r * r;
}
