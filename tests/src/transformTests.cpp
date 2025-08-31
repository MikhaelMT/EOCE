#include <gtest/gtest.h>
#include "Transform.h"

class TestTransform : public ::testing::Test {
protected:

	void testRotationToQuat()
	{
		Transform transform;
		transform.RotationToQuat(20, glm::dvec3(0.0, 0.0, 1.0));
		transform.RotationToQuat(20, glm::dvec3(0.0, 0.0, 1.0));
		glm::dvec3 testVector = glm::dvec3(10.0, 10.0, 0.0);
		testVector = testVector * transform.quaternion;

		EXPECT_NEAR(testVector.x, 14.088320528055174, 0.01);
		EXPECT_NEAR(testVector.y, 1.232568334324387, 0.01);
		transform.ResetRotation();
	}
	
	void testRotationToQuat3D()
	{
		Transform transform;
		transform.RotationToQuat(20, glm::dvec3(0.0, 0.0, 1.0));
		transform.RotationToQuat(20, glm::dvec3(0.0, 0.0, 1.0));
		transform.RotationToQuat(20, glm::dvec3(1.0, 0.0, 0.0));
		glm::dvec3 testVector = glm::dvec3(10.0, 10.0, 10.0);
		testVector = transform.quaternion * testVector;
		EXPECT_NEAR(testVector.x, 1.233, 0.01);
		EXPECT_NEAR(testVector.y, 9.818, 0.01);
		EXPECT_NEAR(testVector.z, 14.215, 0.01);
		transform.ResetRotation();
	}

	void testRotationToQuatZero()
	{
		Transform transform;
		transform.RotationToQuat(20, glm::dvec3(0.0, 0.0, 1.0));
		transform.RotationToQuat(20, glm::dvec3(0.0, 0.0, 1.0));
		glm::dvec3 testVector = glm::dvec3(0.0, 0.0, 0.0);
		testVector = testVector * transform.quaternion;

		EXPECT_NEAR(testVector.x, 0.0, 0.01);
		EXPECT_NEAR(testVector.y, 0.0, 0.01);
		transform.ResetRotation();
	}
};

TEST_F(TestTransform, _2DRotationToQuat)
{
	testRotationToQuat();
}

TEST_F(TestTransform, ZeroRotationToQuat)
{
	testRotationToQuatZero();
}

TEST_F(TestTransform, _3DRotationToQuat)
{
	testRotationToQuat3D();
}