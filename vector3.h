#pragma once
#include <math.h>

class Vector3
{
public:
	float x, y, z;

	Vector3() {}

	Vector3(const Vector3& a) :x(a.x), y(a.y), z(a.z) {}

	Vector3(float nx, float ny, float nz) :x(nx), y(ny), z(nz) {}

	Vector3& operator =(const Vector3& a)
	{
		x = a.x;
		y = a.y;
		z = a.z;
		return *this;
	}

	bool operator ==(const Vector3& a) const
	{
		return (x == a.x && y == a.y && z == a.z);
	}

	bool operator !=(const Vector3& a) const
	{
		return (x != a.x || y != a.y || z != a.z);
	}

	void zero()
	{
		x = y = z = 0.0f;
	}

	Vector3 operator - () const
	{
		return Vector3(-x, -y, -z);
	}

	Vector3 operator +(const Vector3& a) const
	{
		return Vector3(x + a.x, y + a.y, z + a.z);
	}

	Vector3 operator -(const Vector3& a) const
	{
		return Vector3(x - a.x, y - a.y, z - a.z);
	}

	Vector3 operator *(float a) const
	{
		return Vector3(x * a, y * a, z * a);
	}

	Vector3 operator /(const float a) const
	{
		float oneOverA = 1.0f / a;
		return Vector3(x * oneOverA, y * oneOverA, z * oneOverA);
	}

	Vector3& operator +=(const Vector3& a)
	{
		x += a.x;
		y += a.y;
		z += a.z;
		return *this;
	}

	Vector3& operator -=(const Vector3& a)
	{
		x -= a.x;
		y -= a.y;
		z -= a.z;
		return *this;
	}

	Vector3& operator *=(float a)
	{
		x *= a;
		y *= a;
		z *= a;
		return *this;
	}

	Vector3& operator /=(float a)
	{
		float oneOverA = 1.0f / a;
		x *= oneOverA;
		y *= oneOverA;
		z *= oneOverA;
		return *this;
	}

	void normalize()
	{
		float magSq = x * x + y * y + z * z;
		if (magSq > 0.0f)
		{
			float mag = 1.0f / sqrtf(magSq);
			x *= mag;
			y *= mag;
			z *= mag;
		}
	}

	Vector3 operator*(const Vector3& a) const 
	{
		return Vector3(x * a.x, y * a.y, z * a.z);
	}

	float length() const
	{
		return sqrtf(x * x + y * y + z * z);
	}

	float lengthSquared() const
	{
		return x * x + y * y + z * z;
	}

	float dot(const Vector3& a) const 
	{ 
		return x * a.x + y * a.y + z * a.z; 
	}

	static Vector3 Cross(const Vector3& a, const Vector3& b)
	{
		return Vector3(
			a.y * b.z - a.z * b.y,
			a.z * b.x - a.x * b.z,
			a.x * b.y - a.y * b.x
		);
	}

	Vector3 normalized() const
	{
		float len = sqrtf(x * x + y * y + z * z);
		if (len > 1e-6f)
			return Vector3(x / len, y / len, z / len);
		return Vector3(0, 0, 0);
	}


};