#include <Effekseer.h>

#include <Effekseer.SIMD.h>

#include "../TestHelper.h"

void TestQuaternionf()
{
	using namespace Effekseer::SIMD;

	const auto eps = 0.00001f;
	{
		const auto q = Quaternionf::FromMatrix(Mat44f::RotationX(Effekseer::EFK_PI / 2.0f));
		if (fabsf(q.GetX() - sin(Effekseer::EFK_PI / 4.0f)) > eps)
		{
			throw "Failed";
		}

		if (fabsf(q.GetY() - 0.0f) > eps)
		{
			throw "Failed";
		}

		if (fabsf(q.GetZ() - 0.0f) > eps)
		{
			throw "Failed";
		}
	}
}

TestRegister Math_TestQuaternionf("Math.Quaternionf", []() -> void
								  { TestQuaternionf(); });

namespace
{

const float kEps = 0.0001f;
const float kFastEps = 0.001f;

void ExpectIdentity3(Effekseer::Matrix43& m)
{
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			EXPECT_EQUAL_NEAR(m.Value[i][j], i == j ? 1.0f : 0.0f, kEps);
		}
	}
}

void ExpectIdentity3(const Effekseer::SIMD::Mat43f& m)
{
	EXPECT_EQUAL_NEAR(m.X.GetX(), 1.0f, kEps);
	EXPECT_EQUAL_NEAR(m.X.GetY(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.X.GetZ(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Y.GetX(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Y.GetY(), 1.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Y.GetZ(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Z.GetX(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Z.GetY(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Z.GetZ(), 1.0f, kEps);
}

void ExpectIdentity3(const Effekseer::SIMD::Mat44f& m)
{
	EXPECT_EQUAL_NEAR(m.X.GetX(), 1.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Y.GetY(), 1.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Z.GetZ(), 1.0f, kEps);
	EXPECT_EQUAL_NEAR(m.X.GetY(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.X.GetZ(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Y.GetX(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Y.GetZ(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Z.GetX(), 0.0f, kEps);
	EXPECT_EQUAL_NEAR(m.Z.GetY(), 0.0f, kEps);
}

void ExpectRotation3(const Effekseer::Matrix43& actual, const Effekseer::Matrix43& expected)
{
	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			EXPECT_EQUAL_NEAR(actual.Value[i][j], expected.Value[i][j], kEps);
		}
	}
}

void ExpectRotation3(const Effekseer::SIMD::Mat43f& actual, const Effekseer::Matrix43& expected)
{
	for (int i = 0; i < 3; i++)
	{
		const float x = i == 0 ? actual.X.GetX() : (i == 1 ? actual.X.GetY() : actual.X.GetZ());
		const float y = i == 0 ? actual.Y.GetX() : (i == 1 ? actual.Y.GetY() : actual.Y.GetZ());
		const float z = i == 0 ? actual.Z.GetX() : (i == 1 ? actual.Z.GetY() : actual.Z.GetZ());
		EXPECT_EQUAL_NEAR(x, expected.Value[i][0], kEps);
		EXPECT_EQUAL_NEAR(y, expected.Value[i][1], kEps);
		EXPECT_EQUAL_NEAR(z, expected.Value[i][2], kEps);
	}
}

void ExpectRotation3(const Effekseer::SIMD::Mat44f& actual, const Effekseer::Matrix43& expected)
{
	for (int i = 0; i < 3; i++)
	{
		const float x = i == 0 ? actual.X.GetX() : (i == 1 ? actual.X.GetY() : actual.X.GetZ());
		const float y = i == 0 ? actual.Y.GetX() : (i == 1 ? actual.Y.GetY() : actual.Y.GetZ());
		const float z = i == 0 ? actual.Z.GetX() : (i == 1 ? actual.Z.GetY() : actual.Z.GetZ());
		EXPECT_EQUAL_NEAR(x, expected.Value[i][0], kEps);
		EXPECT_EQUAL_NEAR(y, expected.Value[i][1], kEps);
		EXPECT_EQUAL_NEAR(z, expected.Value[i][2], kEps);
	}
}

void ExpectOrthonormal3(const Effekseer::Matrix43& m)
{
	for (int i = 0; i < 3; i++)
	{
		float len2 = 0.0f;
		for (int j = 0; j < 3; j++)
		{
			len2 += m.Value[i][j] * m.Value[i][j];
		}
		EXPECT_EQUAL_NEAR(len2, 1.0f, kEps);
	}
	for (int i = 0; i < 3; i++)
	{
		for (int j = i + 1; j < 3; j++)
		{
			float dot = 0.0f;
			for (int k = 0; k < 3; k++)
			{
				dot += m.Value[i][k] * m.Value[j][k];
			}
			EXPECT_EQUAL_NEAR(dot, 0.0f, kEps);
		}
	}
}

} // namespace

void TestGetSRTZeroAxis()
{
	using namespace Effekseer;
	using namespace Effekseer::SIMD;

	Matrix43 rot43;
	rot43.RotationZ(0.5f);
	Vector3D t43 = {1.0f, 2.0f, 3.0f};
	Mat43f rot43f(rot43);
	Mat44f rot44f(Mat44f::RotationZ(0.5f));
	Vec3f t43f(1.0f, 2.0f, 3.0f);

	// Matrix43: all zero, one zero axis, two zero axes, negative scale.
	{
		Matrix43 m;
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				m.Value[i][j] = 0.0f;
			}
		}
		m.Value[3][0] = t43.X;
		m.Value[3][1] = t43.Y;
		m.Value[3][2] = t43.Z;

		Vector3D s, t;
		Matrix43 r;
		r.Indentity();
		m.GetSRT(s, r, t);
		EXPECT_TRUE(s.X == 0.0f && s.Y == 0.0f && s.Z == 0.0f);
		EXPECT_TRUE(t.X == t43.X && t.Y == t43.Y && t.Z == t43.Z);
		EXPECT_TRUE(r.IsValid());
		ExpectIdentity3(r);
	}
	{
		Matrix43 m;
		m.SetSRT({0.0f, 2.0f, 3.0f}, rot43, t43);
		Vector3D s, t;
		Matrix43 r;
		r.Indentity();
		m.GetSRT(s, r, t);
		EXPECT_EQUAL_NEAR(s.X, 0.0f, kEps);
		EXPECT_EQUAL_NEAR(s.Y, 2.0f, kEps);
		EXPECT_EQUAL_NEAR(s.Z, 3.0f, kEps);
		EXPECT_EQUAL_NEAR(t.X, t43.X, kEps);
		EXPECT_EQUAL_NEAR(t.Y, t43.Y, kEps);
		EXPECT_EQUAL_NEAR(t.Z, t43.Z, kEps);
		EXPECT_TRUE(r.IsValid());
		ExpectRotation3(r, rot43);
	}
	{
		Matrix43 m;
		m.SetSRT({0.0f, 0.0f, 3.0f}, rot43, t43);
		Vector3D s, t;
		Matrix43 r;
		r.Indentity();
		m.GetSRT(s, r, t);
		EXPECT_EQUAL_NEAR(s.X, 0.0f, kEps);
		EXPECT_EQUAL_NEAR(s.Y, 0.0f, kEps);
		EXPECT_EQUAL_NEAR(s.Z, 3.0f, kEps);
		EXPECT_TRUE(r.IsValid());
		ExpectOrthonormal3(r);
		for (int j = 0; j < 3; j++)
		{
			EXPECT_EQUAL_NEAR(r.Value[2][j], rot43.Value[2][j], kEps);
		}
	}
	{
		Matrix43 m;
		m.SetSRT({2.0f, 0.0f, 3.0f}, rot43, t43);
		Vector3D s, t;
		Matrix43 r;
		m.GetSRT(s, r, t);
		EXPECT_EQUAL_NEAR(s.X, 2.0f, kEps);
		EXPECT_EQUAL_NEAR(s.Y, 0.0f, kEps);
		EXPECT_EQUAL_NEAR(s.Z, 3.0f, kEps);
		EXPECT_TRUE(r.IsValid());
		ExpectRotation3(r, rot43);
	}
	{
		Matrix43 m;
		m.SetSRT({-1.0f, 2.0f, 3.0f}, rot43, t43);
		Vector3D s, t;
		Matrix43 r;
		m.GetSRT(s, r, t);
		EXPECT_EQUAL_NEAR(s.X, 1.0f, kEps);
		EXPECT_EQUAL_NEAR(s.Y, 2.0f, kEps);
		EXPECT_EQUAL_NEAR(s.Z, 3.0f, kEps);
		EXPECT_TRUE(r.IsValid());
	}
	{
		Matrix43 m;
		m.SetSRT({0.0f, 2.0f, 3.0f}, rot43, t43);
		Matrix43 r;
		m.GetRotation(r);
		EXPECT_TRUE(r.IsValid());
		ExpectRotation3(r, rot43);
	}

	// SIMD Mat43f: all zero, one zero axis, two zero axes, negative scale.
	{
		Mat43f m = Mat43f::Scaling(0.0f, 0.0f, 0.0f);
		m.SetTranslation(t43f);
		Vec3f s, t;
		Mat43f r = Mat43f::Identity;
		m.GetSRT(s, r, t);
		EXPECT_TRUE(s.GetX() == 0.0f && s.GetY() == 0.0f && s.GetZ() == 0.0f);
		EXPECT_EQUAL_NEAR(t.GetX(), t43f.GetX(), kEps);
		EXPECT_EQUAL_NEAR(t.GetY(), t43f.GetY(), kEps);
		EXPECT_EQUAL_NEAR(t.GetZ(), t43f.GetZ(), kEps);
		EXPECT_TRUE(r.IsValid());
		ExpectIdentity3(r);
	}
	{
		Mat43f m = Mat43f::SRT(Vec3f(0.0f, 2.0f, 3.0f), rot43f, t43f);
		Vec3f s, t;
		Mat43f r;
		m.GetSRT(s, r, t);
		EXPECT_EQUAL_NEAR(s.GetX(), 0.0f, kEps);
		EXPECT_EQUAL_NEAR(s.GetY(), 2.0f, kEps);
		EXPECT_EQUAL_NEAR(s.GetZ(), 3.0f, kEps);
		EXPECT_TRUE(r.IsValid());
		ExpectRotation3(r, rot43);
	}
	{
		Mat43f m = Mat43f::SRT(Vec3f(0.0f, 0.0f, 3.0f), rot43f, t43f);
		Vec3f s, t;
		Mat43f r;
		m.GetSRT(s, r, t);
		EXPECT_EQUAL_NEAR(s.GetX(), 0.0f, kEps);
		EXPECT_EQUAL_NEAR(s.GetY(), 0.0f, kEps);
		EXPECT_EQUAL_NEAR(s.GetZ(), 3.0f, kEps);
		EXPECT_TRUE(r.IsValid());
	}
	{
		Mat43f m = Mat43f::SRT(Vec3f(-1.0f, 2.0f, 3.0f), rot43f, t43f);
		Vec3f s, t;
		Mat43f r;
		m.GetSRT(s, r, t);
		EXPECT_EQUAL_NEAR(s.GetX(), 1.0f, kFastEps);
		EXPECT_EQUAL_NEAR(s.GetY(), 2.0f, kFastEps);
		EXPECT_EQUAL_NEAR(s.GetZ(), 3.0f, kFastEps);
		EXPECT_TRUE(r.IsValid());
	}
	{
		Mat43f m = Mat43f::SRT(Vec3f(0.0f, 2.0f, 3.0f), rot43f, t43f);
		Mat43f r = m.GetRotation();
		EXPECT_TRUE(r.IsValid());
		ExpectRotation3(r, rot43);
	}

	// SIMD Mat44f: all zero and one zero axis.
	{
		Mat44f m = Mat44f::Scaling(0.0f, 0.0f, 0.0f);
		m.SetTranslation(t43f);
		Vec3f s, t;
		Mat44f r = Mat44f::Identity;
		m.GetSRT(s, r, t);
		EXPECT_TRUE(s.GetX() == 0.0f && s.GetY() == 0.0f && s.GetZ() == 0.0f);
		ExpectIdentity3(r);
	}
	{
		Mat44f m = Mat44f::SRT(Vec3f(0.0f, 2.0f, 3.0f), rot44f, t43f);
		Vec3f s, t;
		Mat44f r;
		m.GetSRT(s, r, t);
		EXPECT_EQUAL_NEAR(s.GetX(), 0.0f, kEps);
		EXPECT_EQUAL_NEAR(s.GetY(), 2.0f, kEps);
		EXPECT_EQUAL_NEAR(s.GetZ(), 3.0f, kEps);
		EXPECT_TRUE(r.IsValid());
		ExpectRotation3(r, rot43);
	}
	{
		Mat44f m = Mat44f::SRT(Vec3f(0.0f, 2.0f, 3.0f), rot44f, t43f);
		Mat44f r = m.GetRotation();
		EXPECT_TRUE(r.IsValid());
		ExpectRotation3(r, rot43);
	}
}

TestRegister Math_TestGetSRTZeroAxis("Math.GetSRTZeroAxis", []() -> void
									 { TestGetSRTZeroAxis(); });
