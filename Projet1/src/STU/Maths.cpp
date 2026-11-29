#include "Maths.h"
#include <iostream>

namespace Maths {

	int GenerateRandomNumber(int min, int max)
	{
		int randomNumber = rand() % (max - min + 1) + min;
		return randomNumber;
	}


	float GetDistance(float x1, float y1, float x2, float y2) {
		float distX = (x1 - x2) * (x1 - x2);
		float distY = (y1 - y2) * (y1 - y2);
		return std::sqrt(distX + distY);
	}
}