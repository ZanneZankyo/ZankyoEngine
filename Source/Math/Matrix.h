#pragma once

#include "Vector.h"

struct Matrix3f
{
	union
	{
		struct
		{
			Vector3f i;
			Vector3f j;
			Vector3f k;
		};
		
		struct
		{
			float m00, m01, m02;
			float m10, m11, m12;
			float m20, m21, m22;
		};

		float m[9];
	};
	Matrix3f() : i(), j(), k() {}
};

struct Matrix4f
{
	union
	{
		struct
		{
			Vector4f i;
			Vector4f j;
			Vector4f k;
			Vector4f t;
		};
		
		struct
		{
			float m00, m01, m02, m03;
			float m10, m11, m12, m13;
			float m20, m21, m22, m23;
			float m30, m31, m32, m33;
		};

		float m[16];
	};
	Matrix4f() : i(), j(), k(), t() {}
};