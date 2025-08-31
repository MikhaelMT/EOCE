#pragma once

#include "ADSystem.h"
#include "UAV.h"
#include "InitialData.h"
#include <omp.h>

/*!\brief Класс для вызова различных сценариев стрельбы по цели
* 
*	Сценарии:\n
*	-Сценарий стрельбы по статичной цели;\n
*	-Сценарий стрельбы по пикирующей цели;\n
*	-Сценарий стрельбы по цели, пролетающей мимо комплекса;\n
*	\n
* Примечание: конкретная стрельба по цели осуществляется через класс ShootingModel
*/ 
class Scenario
{
public:
	//! Перечисление для хранения типа сценария
	enum class ScenarioType {
		Static, NozeDive, FlyPast
	};

	/*!\brief Функция стрельбы по статичной цели
	* 
	* В результате выполнения функции будут получены результаты в папку RESULTS
	*
	* \param weaponSystem комплекс противодействия БПЛА
	* \param uav БПЛА
	* \param initialData исходные данные для расчета
	*/
	void StaticTarget(ADSPWeaponSystem weaponSystem, UAV uav, InitialData initialData);

	/*!\brief Функция стрельбы по пикирующей цели
	*
	* В результате выполнения функции будут получены результаты в папку RESULTS
	* 
	* \param weaponSystem комплекс противодействия БПЛА
	* \param uav БПЛА
	* \param initialData исходные данные для расчета
	*/
	void NoseDive(ADSPWeaponSystem weaponSystem, UAV uav, InitialData initialData);

	/*!\brief Функция стрельбы по цели, пролетающей мимо комплекса
	*
	* В результате выполнения функции будут получены результаты в папку RESULTS
	*
	* \param weaponSystem комплекс противодействия БПЛА
	* \param uav БПЛА
	* \param initialData исходные данные для расчета
	*/
	void FlyPast(ADSPWeaponSystem weaponSystem, UAV uav, InitialData initialData);

	void FlyPast3D(ADSPWeaponSystem& weaponSystem, UAV& uav, InitialData& initialData);
};