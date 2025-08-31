#pragma once

#include "Transform.h"
#include "SmallArms.h"
#include "RWS.h"
#include "Ammo.h"
#include "FCS.h"

//Anti-Drone Self-Defence Weapon System

///Класс комплекса поражения
class ADSPWeaponSystem {
public:
	//В ПВО терминологии координату z называют параметром
	Transform transform;
	SmallArms smallArms;
	RWS rws;
	Ammo ammo;
	FireControlSystem fireControl;
	ExternalBallisticsData externalBallisticsData; 
};