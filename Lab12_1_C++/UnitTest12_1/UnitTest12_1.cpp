#include "pch.h"
#include "CppUnitTest.h"
#include"../Lab12_1_C++/Lab12_1_C++.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest121
{
	TEST_CLASS(UnitTest121)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			char fname[] = "test.bin";

			double p[5] = { 20, 3, 4, 5, 6 };
			ofstream fout(fname, ios::binary);
			for (int i = 0; i < 5; i++)
				fout.write((char*)&p[i], sizeof(double));
			fout.close();

			double t = AvgMaxMinBIN(fname);
			Assert::AreEqual(t, 11.5);
		}
	};
}
