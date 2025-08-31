#include <gtest/gtest.h>
#include <Utilities.h>

class TestApproximation : public ::testing::Test {
protected:

	void testApproximation()
	{
		// јппроксимаци¤ кривой
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 3.97, 10.33, 28.86}, std::vector<double>{0, 6, 12, 19.02}, 28.86, 3), 19.02, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 3.97, 10.33, 28.86}, std::vector<double>{0, 6, 12, 19.02}, 3.97, 3), 6, 0);

		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 3.97, 10.33, 28.86, 39.07}, std::vector<double>{0, 6, 12, 19.02, 19.76}, 39.07, 4), 19.76, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 3.97, 10.33, 28.86, 39.07}, std::vector<double>{0, 6, 12, 19.02, 19.76}, 3.97, 4), 6, 0);

		// јппроксимаци¤ линейной функции
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 8, 16, 28.86, 44.27}, std::vector<double>{0, 7.77, 15.54, 28.36, 43}, 8, 3), 7.77, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 8, 16, 28.86, 44.27}, std::vector<double>{0, 7.77, 15.54, 28.36, 43}, 44.27, 3), 43, 0);

		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 8, 16, 28.86, 44.27}, std::vector<double>{0, 7.77, 15.54, 28.36, 43}, 8, 4), 7.77, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 8, 16, 28.86, 44.27}, std::vector<double>{0, 7.77, 15.54, 28.36, 43}, 44.27, 4), 43, 0);
	}

	void testApproximation_2()
	{
		// јппроксимаци¤ кривой
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -3.97, -10.33, -28.86}, std::vector<double>{0, -6, -12, -19.02}, -28.86, 3), -19.02, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -3.97, -10.33, -28.86}, std::vector<double>{0, -6, -12, -19.02}, -3.97, 3), -6, 0);

		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -3.97, -10.33, -28.86, -39.07}, std::vector<double>{0, -6, -12, -19.02, -19.76}, -39.07, 4), -19.76, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -3.97, -10.33, -28.86, -39.07}, std::vector<double>{0, -6, -12, -19.02, -19.76}, -3.97, 4), -6, 0);

		// јппроксимаци¤ линейной функции
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -8, -16, -28.86, -44.27}, std::vector<double>{0, -7.77, -15.54, -28.36, -43}, -8, 3), -7.77, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -8, -16, -28.86, -44.27}, std::vector<double>{0, -7.77, -15.54, -28.36, -43}, -44.27, 3), -43, 0);

		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -8, -16, -28.86, -44.27}, std::vector<double>{0, -7.77, -15.54, -28.36, -43}, -8, 4), -7.77, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -8, -16, -28.86, -44.27}, std::vector<double>{0, -7.77, -15.54, -28.36, -43}, -44.27, 4), -43, 0);

		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -8, -16, -28.86, -44.27}, std::vector<double>{0, -7.77, -15.54, -28.36, -43}, -44.27, 5), -43, 0);

	}

	void testApproximation_3()
	{
		// јппроксимаци¤ кривой c точками разных знаков
		// P.S поставила допуск +- 0.6, потому что на минусе т¤желовато аппроксимируетс¤ 3-¤ степень, но приемлемо в целом
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-23.07, -18.06, 9.37, 16.1}, std::vector<double>{-7.93, -4, 6.65, 12.53}, -23.07, 3), -7.93, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-23.07, -18.06, 9.37, 16.1}, std::vector<double>{-7.93, -4, 6.65, 12.53}, 16.1, 3), 12.53, 0);

		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-32.98, -23.07, -18.06, 9.37, 16.1}, std::vector<double>{-19.97, -7.93, -4, 6.65, 12.53}, -32.98, 4), -19.97, 0);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-32.98, -23.07, -18.06, 9.37, 16.1}, std::vector<double>{-19.97, -7.93, -4, 6.65, 12.53}, 16.1, 4), 12.53, 0);

		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-32.98, -23.07, -18.06, 9.37, 16.1}, std::vector<double>{-19.97, -7.93, -4, 6.65, 12.53}, 16.1, 6), 12.53, 0);
	}

	void testApproximation_4()
	{
		// јппроксимаци¤ кривой
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 3.97, 10.33, 28.86}, std::vector<double>{0, 6, 12, 19.02}, 14.51, 3), 14, 0.5);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 3.97, 10.33, 28.86, 39.07}, std::vector<double>{0, 6, 12, 19.02, 19.76}, 2.39, 4), 3.94, 0.1);

		// јппроксимаци¤ линейной функции
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-10.83, 0, 8, 16, 28.86, 44.27}, std::vector<double>{-11.55, 0, 7.77, 15.54, 28.36, 43}, 20.5, 3), 19.92, 0.3);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, -8, -10.83, -16, -28.86, -44.27}, std::vector<double>{0, -7.77, -11.55, -15.54, -28.36, -43}, -5.42, 4), -5.77, 0.1);

		//// јппроксимаци¤ кривой c точками разных знаков
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-23.07, -18.06, 9.37, 16.1}, std::vector<double>{-7.93, -4, 6.65, 12.53}, -20.56, 3), -5.97, 0.5);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-32.98, -23.07, -18.06, 9.37, 16.1}, std::vector<double>{-19.97, -7.93, -4, 6.65, 12.53}, -28.03, 4), -13.95, 0.8);
	}

	void testExtrapolation()
	{
		// Ёкстрапол¤ци¤ возрастающей кривой
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 3.97, 10.33, 28.86, 39.07, 50.02}, std::vector<double>{0, 6, 12, 19.02, 19.76, 20.27}, 64.78, 3), 25.75, 2);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{0, 3.97, 10.33, 28.86, 39.07, 50.02, 64.78}, std::vector<double>{0, 6, 12, 19.02, 19.76, 20.27, 25.75}, 70.15, 4), 30.23, 1);

		// Ёкстрапол¤ци¤ ѕќ„“» линейной функции
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-10.83, 0, 8, 16, 28.86, 44.27}, std::vector<double>{-11.55, 0, 7.77, 15.54, 28.86, 44.27}, 64.78, 3), 60.66, 6); // —пециально задано большое рассто¤ние между точкой 
		                                                                                                                                                                      // аппроксимации и точкой в векторе
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-10.83, 0, 8, 16, 28.86, 44.27, 60.66}, std::vector<double>{-11.55, 0, 7.77, 15.54, 28.86, 44.27, 64.78}, -16.74, 4), -18.34, 1);

		// Ёкстрапол¤ци¤ кривой с точками разных знаков
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-37.11, -24.6, -14.6, -6, 0, 16, 26.47}, std::vector<double>{23.12, 17.7, 17.89, 11.88, 0, -17.37, -17.95}, -44.78, 4), 32.1, 3);
		EXPECT_NEAR(Utilities::Interpol(std::vector<double>{-37.11, -24.6, -14.6, -6, 0, 16, 26.47}, std::vector<double>{23.12, 17.7, 17.89, 11.88, 0, -17.37, -17.95}, 27.29,  4), -17.37, 3);
	}

};


class TestApproximationMapInput : public::testing::Test
{
protected:

	void testApproximation()
	{
		std::map<double, double> independentAndDependentVariables;
		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(3.97, 6));
		independentAndDependentVariables.insert(std::make_pair(10.33, 12));
		independentAndDependentVariables.insert(std::make_pair(28.86, 19.02));

		// јппроксимаци¤ кривой
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 28.86, Utilities::PolynomialDegree::four), 19.02, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 3.97,  Utilities::PolynomialDegree::three), 6, 0);
		
		independentAndDependentVariables.insert(std::make_pair(39.07, 19.76));

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 39.07, Utilities::PolynomialDegree::four), 19.76, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 3.97,  Utilities::PolynomialDegree::three), 6, 0);
		independentAndDependentVariables.clear();

		//// јппроксимаци¤ линейной функции

		// ѕроверка сортировки данных
		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(16, 15.54));
		independentAndDependentVariables.insert(std::make_pair(44.27, 43));
		independentAndDependentVariables.insert(std::make_pair(8, 7.77));
		independentAndDependentVariables.insert(std::make_pair(28.86, 28.36));

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 8,     Utilities::PolynomialDegree::three), 7.77, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 44.27, Utilities::PolynomialDegree::three), 43,  0);

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 8,     Utilities::PolynomialDegree::four), 7.77, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 44.27, Utilities::PolynomialDegree::four), 43,   0);
	}

	void testApproximation_2()
	{
		std::map<double, double> independentAndDependentVariables;
		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(-3.97, -6));
		independentAndDependentVariables.insert(std::make_pair(-10.33, -12));
		independentAndDependentVariables.insert(std::make_pair(-28.86, -19.02));

		// јппроксимаци¤ кривой
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -28.86, Utilities::PolynomialDegree::three), -19.02, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -3.97,  Utilities::PolynomialDegree::three), -6, 0);

		independentAndDependentVariables.insert(std::make_pair(-39.07, -19.76));

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -39.07, Utilities::PolynomialDegree::four), -19.76, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -3.97,  Utilities::PolynomialDegree::four), -6, 0);
		independentAndDependentVariables.clear();

		// јппроксимаци¤ линейной функции
		
		// ѕроверка сортировки данных
		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(-16, -15.54));
		independentAndDependentVariables.insert(std::make_pair(-44.27, -43));
		independentAndDependentVariables.insert(std::make_pair(-8, -7.77));
		independentAndDependentVariables.insert(std::make_pair(-28.86, -28.36));

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -8,     Utilities::PolynomialDegree::three), -7.77, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -44.27, Utilities::PolynomialDegree::three), -43, 0);

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -8,     Utilities::PolynomialDegree::four), -7.77, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -44.27, Utilities::PolynomialDegree::four), -43, 0);

	}

	void testApproximation_3()
	{
		// јппроксимаци¤ кривой c точками разных знаков

		// ѕроверка сортировки данных
		std::map<double, double> independentAndDependentVariables;
		independentAndDependentVariables.insert(std::make_pair(16.1, 12.53));
		independentAndDependentVariables.insert(std::make_pair(-18.06, -4));
		independentAndDependentVariables.insert(std::make_pair(-23.07, -7.93));
		independentAndDependentVariables.insert(std::make_pair(9.37, 6.65));

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -23.07, Utilities::PolynomialDegree::three), -7.93, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 16.1,   Utilities::PolynomialDegree::three), 12.53, 0);

		independentAndDependentVariables.insert(std::make_pair(-32.98, -19.97));

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -32.98, Utilities::PolynomialDegree::four), -19.97, 0);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 16.1,   Utilities::PolynomialDegree::four), 12.53, 0);

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 16.1, Utilities::PolynomialDegree::four), 12.53, 0);
	}

	void testApproximation_4()
	{
		std::map<double, double> independentAndDependentVariables;
		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(3.97, 6));
		independentAndDependentVariables.insert(std::make_pair(10.33, 12));
		independentAndDependentVariables.insert(std::make_pair(28.86, 19.02));

		// јппроксимаци¤ кривой
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 14.51, Utilities::PolynomialDegree::three), 14, 0.5);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 2.39,  Utilities::PolynomialDegree::four), 3.94, 0.1);
		independentAndDependentVariables.clear();

		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(16, 15.54));
		independentAndDependentVariables.insert(std::make_pair(44.27, 43));
		independentAndDependentVariables.insert(std::make_pair(8, 7.77));
		independentAndDependentVariables.insert(std::make_pair(28.86, 28.36));
		independentAndDependentVariables.insert(std::make_pair(-10.83, -11.55));

		//// јппроксимаци¤ линейной функции
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 20.5,  Utilities::PolynomialDegree::three), 19.92, 0.3);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -5.42, Utilities::PolynomialDegree::four), -5.77, 0.3);
		independentAndDependentVariables.clear();

		independentAndDependentVariables.insert(std::make_pair(-23.07, -7.93));
		independentAndDependentVariables.insert(std::make_pair(-18.06, -4));
		independentAndDependentVariables.insert(std::make_pair(9.37, 6.65));
		independentAndDependentVariables.insert(std::make_pair(16.1, 12.53));

		////// јппроксимаци¤ кривой c точками разных знаков
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -20.56, Utilities::PolynomialDegree::three), -5.97, 0.5);
		independentAndDependentVariables.clear();

		independentAndDependentVariables.insert(std::make_pair(-32.98, -19.97));
		independentAndDependentVariables.insert(std::make_pair(-23.07, -7.93));
		independentAndDependentVariables.insert(std::make_pair(-18.06, -4));
		independentAndDependentVariables.insert(std::make_pair(9.37, 6.65));
		independentAndDependentVariables.insert(std::make_pair(16.1, 13.53));

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -28.03, Utilities::PolynomialDegree::four), -13.95, 0.8);
	}

	void testExtrapolation()
	{
		std::map<double, double> independentAndDependentVariables;
		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(3.97, 6));
		independentAndDependentVariables.insert(std::make_pair(10.33, 12));
		independentAndDependentVariables.insert(std::make_pair(28.86, 19.02));
		independentAndDependentVariables.insert(std::make_pair(39.07, 19.76));
		independentAndDependentVariables.insert(std::make_pair(50.02, 20.27));

		// Ёкстрапол¤ци¤ возрастающей кривой
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 64.78, Utilities::PolynomialDegree::three), 25.75, 2);

		independentAndDependentVariables.insert(std::make_pair(64.78, 25.75));
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 70.15, Utilities::PolynomialDegree::four), 30.23, 1);
		independentAndDependentVariables.clear();

		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(-10.83, -11.55));
		independentAndDependentVariables.insert(std::make_pair(8, 7.77));
		independentAndDependentVariables.insert(std::make_pair(16, 15.54));
		independentAndDependentVariables.insert(std::make_pair(28.86, 28.86));
		independentAndDependentVariables.insert(std::make_pair(44.27, 44.27));

		// Ёкстрапол¤ци¤ ѕќ„“» линейной функции
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 64.78, Utilities::PolynomialDegree::three), 60.66, 6);

		independentAndDependentVariables.insert(std::make_pair(60.66, 64.78));

		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -16.74, Utilities::PolynomialDegree::four), -18.34, 1);
		independentAndDependentVariables.clear();

		independentAndDependentVariables.insert(std::make_pair(-37.11, 23.12));
		independentAndDependentVariables.insert(std::make_pair(-24.6, 17.7));
		independentAndDependentVariables.insert(std::make_pair(-14.6, 17.89));
		independentAndDependentVariables.insert(std::make_pair(-6, 11.88));
		independentAndDependentVariables.insert(std::make_pair(0, 0));
		independentAndDependentVariables.insert(std::make_pair(16, -17.37));
		independentAndDependentVariables.insert(std::make_pair(26.47, -17.95));

		// Ёкстрапол¤ци¤ кривой с точками разных знаков
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, -44.78, Utilities::PolynomialDegree::four), 32.1, 3);
		EXPECT_NEAR(Utilities::Interpol(independentAndDependentVariables, 27.29,  Utilities::PolynomialDegree::four), -17.37, 3);
	}

};

TEST_F(TestApproximation, PositiveInputs_ValueInPoint) 
{
	testApproximation();
}

TEST_F(TestApproximation, NegativeInputs_ValueInPoint) 
{
	testApproximation_2();
}

TEST_F(TestApproximation, MixedInputs_ValueInPoint) 
{
	testApproximation_3();
}

TEST_F(TestApproximation, ValuesBetweenPoints) 
{
	testApproximation_4();
}

TEST_F(TestApproximation, Extrapolation)
{
	testExtrapolation();
}

TEST_F(TestApproximationMapInput, PositiveInputs_ValueInPoint)
{
	testApproximation();
}

TEST_F(TestApproximationMapInput, NegativeInputs_ValueInPoint)
{
	testApproximation_2();
}

TEST_F(TestApproximationMapInput, MixedInputs_ValueInPoint)
{
	testApproximation_3();
}

TEST_F(TestApproximationMapInput, ValuesBetweenPoints)
{
	testApproximation_4();
}

TEST_F(TestApproximationMapInput, Extrapolation)
{
	testExtrapolation();
}