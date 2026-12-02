/**
 * @file	 Pathfinding.cpp
 * @author	 Yu Xuan
 * @brief	 Source code for random enemy pathfinding
 */

#include "pch.h"
#include "Pathfinding.hpp"

namespace Path {
	Vect randPoint() {
		// AECos/AESin take radians, so convert the random angle
		float direction = AEDegToRad(AERandFloat() * 360.0f);
		float distance = static_cast<float>(AERandFloat() * 200.0f);

		// move in a random direction for a random distance
		return Vect{ distance * AECos(direction), distance * AESin(direction) };
	}
}
