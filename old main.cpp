#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <map>

#include <omp.h>
#define GLM_ENABLE_EXPERIMENTAL

// Start of wxWidgets "Hello World" Program
#include <wx/wxprec.h>

#ifndef WX_PRECOMP
#include <wx/wx.h>
#endif // !WX_PRECOMP

#include "glm/gtx/vector_angle.hpp"
#include "Database.h"
#include "Utilities.h"
#include "SmallArms.h"
#include "ShootingModel.h"
#include "ADSystem.h"
#include "FCS.h"
#include "OutputData.h"
#include "RWS.h"


int main() {


	try {

		Database db;
		ADSPWeaponSystem weaponSystem;

		db.GetSmallArmsData(2, weaponSystem.smallArms);
		db.GetAmmoData(7, weaponSystem.ammo);
	


		// Углы падения для ПКМ - 7.62 х 54 R (из таблиц стрельб ПКМ)
		/*weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(0, 0.001);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(100, 0.05);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(200, 0.1166);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(300, 0.1833);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(400, 0.2833);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(500, 0.4166);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(600, 0.6);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(700, 0.8333);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(800, 1.1166);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(900, 1.4666);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1000, 1.866);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1100, 2.35);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1200, 2.866);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1300, 3.433);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1400, 4.05);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1500, 4.733);*/

		// Углы падения для ГШГ - 7.62 х 54 R (из таблиц стрельб ПКТ)
		/*weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(0, 0.001);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(100, 0.05);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(200, 0.1);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(300, 0.1666);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(400, 0.25);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(500, 0.3666);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(600, 0.5333);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(700, 0.75);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(800, 1.0166);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(900, 1.35);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1000, 1.75);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1100, 2.1666);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1200, 2.65);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1300, 3.1833);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1400, 3.7833);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1500, 4.04);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1600, 5.1);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1700, 5.8833);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1800, 6.7666);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1900, 7.75);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(2000, 8.8333);*/

		//Углы падения для РПК74
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(0, 0.001);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(100, 0.036);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(200, 0.084);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(300, 0.15);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(400, 0.234);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(500, 0.366);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(600, 0.534);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(700, 0.786);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(800, 1.152);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(900, 1.566);
		weaponSystem.smallArms.InsertEstimatedAngleOfIncidence(1000, 2.052);
		

		UAV uav;
		uav.transform.linearVelocity = glm::dvec3(0.0, 0.0, -16.0);
		db.GetUAVData(1, uav);

		//Хардкод ввода типа сопровождения: есть или нет
		weaponSystem.fireControl.typeOfLead = FireControlSystem::TypeOfLead::tracking;

		std::vector range{ 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000 };
		std::vector parameter{0,100,200,300};
		std::vector height{ 100 };



		//-----------------------------------------------------------------
		//Вариант со статичной целью

//		std::map<std::pair<int, int>, double> resultsMap;
//
//		// Захардкодил, нужно сделать ввод данных
//		size_t ammoCapacity = 2000;
//		size_t burstLength = 25;
//
//		size_t burstQuantity = ammoCapacity / burstLength;
//
//		OutputData output;
//#pragma omp parallel for
//		for (int slantRangeC = 100; slantRangeC <= 1000; slantRangeC += 100) {
//			glm::dvec3 normalizedVectorAngle45 = glm::normalize(glm::dvec3(0.0, 100.0, 100.0));
//			glm::dvec3 sourcePosition = normalizedVectorAngle45 * static_cast<double>(slantRangeC);
//			uav.transform.linearVelocity = glm::dvec3(0.0, 0.0, 0.0);
//
//			//Временный объект uav для корректной и независимой многопоточной работы
//			UAV tempUAV = uav;
//			glm::dvec3 lastUavPosition = glm::dvec3(0.0, 0.0, 0.0);
//			double summaryFlightTime = 0;
//			//Не потокобезопасный код, присутствуют зависимые переменные
//			//Цикл поочередной стрельбы по цели
//			for (size_t burstId = 1; burstId <= burstQuantity; ++burstId) {
//				{
//					//Определение точки попадания
//					int aimingPoint = burstLength / 2;
//					ShootingModel sm;
//					if (burstId == 1) {
//						//Ввод исходных данных
//						tempUAV.transform.position = sourcePosition;
//					}
//					else {
//						tempUAV.transform.position = lastUavPosition;
//					}
//
//					auto start = std::chrono::high_resolution_clock::now();
//
//
//					sm.StartCalculationsMultipleBarrels(weaponSystem, tempUAV, burstLength, aimingPoint, 1000, 1);
//
//					auto stop = std::chrono::high_resolution_clock::now();
//					auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
//					std::cout << "Duration = " << duration << '\n';
//
//					lastUavPosition = sm.lastUavPosition;
//					resultsMap.insert({ std::make_pair(sourcePosition.x,sourcePosition.y), sm.GetResult() });
//					std::cout << "BurstId = " << burstId << "_" << sourcePosition.x << " " << sourcePosition.y << " " << sm.GetResult() << '\n';
//
//#pragma omp critical
//					{
//						summaryFlightTime += sm.GetFlightTime();
//						output.burstNumber = burstId;
//						output.hitsFrequency = sm.GetResult();
//						output.slantFiringRange = glm::distance(tempUAV.transform.position, weaponSystem.transform.position);
//						output.x = tempUAV.transform.position.x;
//						output.y = tempUAV.transform.position.y;
//						output.z = tempUAV.transform.position.z;
//						output.xLead = sm.GetLeadPoint().x;
//						output.yLead = sm.GetLeadPoint().y;
//						output.zLead = sm.GetLeadPoint().z;
//						output.flightTime = summaryFlightTime;
//						std::string filename = "1xGShG_5,45_vs_Mavic";
//						filename = filename + "_range_" + std::to_string(slantRangeC);
//						output.writeData(filename);
//					}
//				}
//			}
//		}

		//------------------------------------------------------------------


		//------------------------------------------------------------------
		//Вариант с параметризованной целью
		std::map<std::pair<int, int>, double> resultsMap;

		// Захардкодил, нужно сделать ввод данных
		size_t ammoCapacity = 2000;
		size_t burstLength = 25;

		size_t burstQuantity = ammoCapacity / burstLength;

		OutputData output;
		for (size_t hIndex = 0; hIndex < height.size(); ++hIndex) {
			for (size_t pIndex = 0; pIndex < parameter.size(); ++pIndex) {
#pragma omp parallel for
				for (int rIndex = 0; rIndex < range.size(); ++rIndex)
				{
					{


						//Временный объект uav для корректной и независимой многопоточной работы
						UAV tempUAV = uav;
						glm::dvec3 lastUavPosition = glm::dvec3(0.0, 0.0, 0.0);
						double summaryFlightTime = 0;
						//Не потокобезопасный код, присутствуют зависимые переменные
						//Цикл поочередной стрельбы по цели
						for (size_t burstId = 1; burstId <= burstQuantity; ++burstId) {
							{
								//Определение точки попадания
								int aimingPoint = burstLength / 2;
								ShootingModel sm;
								if (burstId == 1) {
									//Ввод исходных данных
									tempUAV.transform.position = glm::dvec3(parameter[pIndex], height[hIndex], range[rIndex]);
									//Поворот бпла носом на установку (пикирование)
									glm::dvec3 uavNormalazedPos = glm::normalize(tempUAV.transform.position);
									glm::dvec3 uavOnEarthVector = glm::normalize(glm::dvec3(0, 0, tempUAV.transform.position.z));

									double rotateAngle = glm::orientedAngle(uavNormalazedPos, uavOnEarthVector, glm::dvec3(1.0, 0.0, 0.0));
									glm::dmat4 rotationMatrix = glm::rotate(glm::dmat4(1.0), -rotateAngle, glm::dvec3(1.0, 0.0, 0.0)); 
									
									tempUAV.RotateGeometry(rotationMatrix);
									tempUAV.transform.linearVelocity = glm::normalize(weaponSystem.transform.position - tempUAV.transform.position) * glm::length(tempUAV.transform.linearVelocity);
									//-------------------------------------------------
								}
								else {
									tempUAV.transform.position = lastUavPosition;
								}

								bool CanShoot = glm::distance(tempUAV.transform.position, weaponSystem.transform.position) <= weaponSystem.ammo.GetMaxRange();
								if (!CanShoot) {
									//Если не можем стрелять по дальности, то пропускаем очереди
									continue;
								}

								auto start = std::chrono::high_resolution_clock::now();

								sm.StartCalculationsMultipleBarrels(weaponSystem, tempUAV, burstLength, aimingPoint, 100, 1);

								auto stop = std::chrono::high_resolution_clock::now();
								auto duration = duration_cast<std::chrono::milliseconds>(stop - start);
								std::cout << "Duration = " << duration << '\n';

								lastUavPosition = sm.lastUavPosition;
								resultsMap.insert({ std::make_pair(range[rIndex], height[hIndex]), sm.GetResult() });
								std::cout << "BurstId = " << burstId << "_" << range[rIndex] << " " << height[hIndex] << " "<< parameter[pIndex] << " " << sm.GetResult() << '\n';

#pragma omp critical
								{
									summaryFlightTime += sm.GetFlightTime();
									output.burstNumber = burstId;
									output.hitsFrequency = sm.GetResult();
									output.slantFiringRange = glm::distance(tempUAV.transform.position, weaponSystem.transform.position);
									output.x = tempUAV.transform.position.x;
									output.y = tempUAV.transform.position.y;
									output.z = tempUAV.transform.position.z;
									output.xLead = sm.GetLeadPoint().x;
									output.yLead = sm.GetLeadPoint().y;
									output.zLead = sm.GetLeadPoint().z;
									output.flightTime = summaryFlightTime;
									std::string filename = "GShG_5,45_vs_Mavic";
									filename = filename + "_range_" + std::to_string(range[rIndex]) + "_param_" + std::to_string(parameter[pIndex]);
									output.writeData(filename);
								}
							}
						}
					}
				}
			}
		}
		//------------------------------------------------------------------

	}
	catch (const std::exception& e) {
		std::cerr << "\n" << e.what() << "\n";
	}




	////Для РПК74
	//weaponSystem.ammo.InsertMeasuresOfDispersion(0, 0.0001, 0.0001, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(100, 0.1224, 0.1224, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(200, 0.2448, 0.2448, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(300, 0.3672, 0.3672, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(400, 0.4896, 0.4896, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(500, 0.612, 0.612, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(600, 0.7344, 0.7344, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(700, 0.8874, 0.8568, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(800, 1.0404, 0.9792, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(900, 1.1934, 1.1016, 0, 0);
	//weaponSystem.ammo.InsertMeasuresOfDispersion(1000, 1.377, 1.2546, 0, 0);
	//

	//weaponSystem.ammo.InsertEstimatedTimeToArrival(0, 0.0001);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(100, 0.11);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(200, 0.23);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(300, 0.37);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(400, 0.53);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(500, 0.72);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(600, 0.93);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(700, 1.18);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(800, 1.48);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(900, 1.80);
	//weaponSystem.ammo.InsertEstimatedTimeToArrival(1000, 2.15);

	//db.InsertAmmoTable("5.45x39 РПК", 7.62, 1300, 0.01, 960, weaponSystem.ammo);


	//try {
	//	Database db;
	//	
	//	//Hardcoded source data
	//	ADSPWeaponSystem weaponSystem;
	//	//Для пкм
	//	weaponSystem.ammo.InsertMeasuresOfDispersion(100, 0.2876, 0.3029, 0, 0);
	//	weaponSystem.ammo.InsertMeasuresOfDispersion(200, 0.5752, 0.6058, 0, 0);

	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(100, 0.12);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(200, 0.25);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(300, 0.40);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(400, 0.57);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(500, 0.76);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(600, 0.97);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(700, 1.20);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(800, 1.46);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(900, 1.75);
	//	weaponSystem.ammo.InsertEstimatedTimeToArrival(1000, 2.06);

	//	//db.InsertAmmoTable("7.62x54 ГШГ", 7.62, 3150, 0.01, 825, weaponSystem.ammo);
	//	//db.InsertSmallArmsTable("ГШГ", 6000);
	//	//UAV uav;
	//	//Обязательно указываем название файла с .stl расширением
	//	//uav.SetFileName("E95");
	//	//uav.SetGeometryProperties();
	//	//db.InsertAircraftTable("E95 Эникс", 16, 2, 5, 5, 5, 5, uav);
	//		
	//}
	//catch (const std::exception& e) {
	//	std::cerr << "\n" << e.what() << "\n";
	//}

	//HitReg debug
	/*UAV uav;
	uav.SetFileName("uav");
	uav.SetGeometryProperties();
	Transform transform;
	transform.position = glm::dvec3(6390.0f, 6080.0f, 2250.0f);

	uav.SetWorldPosition(transform.position);
	glm::dvec3 view = glm::dvec3(0.0f, 0.0f, 0.0f);
	uav.ProjectionOnPosition(view);
	ShootingModel sm;
	glm::dvec2 hit = glm::dvec2(0.0, 0.0);
	sm.IsHitRegistration2D(uav, hit);*/



	/*
	//DATABASE DEBUG
	try {
		Database db;
		UAV uav;
		uav.SetFileName("uav");
		uav.SetGeometryProperties();
		Ammo ammo;
		ammo.InsertMeasuresOfDispersion(50, 1, 1.1, 2.1, 2.2);
		ammo.InsertMeasuresOfDispersion(100, 2, 3.1, 5.1, 6.2);
		SmallArms smallArms;
		std::map<double, double> dispersion{ {1, 5}, { 5, 1} };
		db.InsertAmmoTable("5.45", 5.45, 1200, 5, 600, ammo);
		Ammo ammocheck;
		db.GetAmmoData(1, ammocheck);
		db.InsertSmallArmsTable("Vasya", 5000);
		//db.DeleteSmallArmsTableRow(1);
		db.EditSmallArmsTableRow(1, "Mikhael", 0.1);
		db.InsertRWSTable("JOJO", 50, 100);
		db.EditRWSTableRow(1, "sdaf", 111, 777);
		db.InsertAircraftTable("kp", 200, 20, 50, 5, 5, 5, uav);
		UAV checkUav;
		db.GetUAVData(5, checkUav);
	}
	catch (const std::exception& e){
		std::cerr << "\n" << e.what() << "\n";
	}
	*/

	//Ammo checkAmmo;
	//checkAmmo.SetMeasuresOfDispersion(1, 2, 3, 4);
	//db.EditAmmoTableRow(10, "4.54", 120, 200, 50, 660, checkAmmo);

	//checkUav.SetFileName("second");
	//checkUav.SetGeometryProperties();
	//checkUav.SetMass(123);

	//db.EditAircraftTableRow(10, "UFO", 667, 200, 250, 10, 10, 10, checkUav);

	//db.GetSmallArmsData(2, smallArms);
	//db.InsertAmmoTable("jo", 120, 150, 50, 600, ammo);
	//db.GetAmmoData(1, ammo);
	//db.DeleteAmmoTableRow(1);
	//db.DeleteAircraftTableRow(1);
	//db.InsertAmmoTable("jo", 120, 150, 50, 600, ammo);
	//db.InsertAircraftTable("kp", 200, 20, 50, 5, 5, 5, uav);


	//ProjectionDebug
	/*
	UAV uav;
	uav.SetFileName("uav");
	uav.SetGeometryProperties();
	Transform transform;
	transform.position = glm::dvec3(6390.0f, 6080.0f, 2250.0f);

	uav.SetWorldPosition(transform.position);
	glm::dvec3 view = glm::dvec3(0.0f, 0.0f, 0.0f);
	uav.ProjectionOnPosition(view);
	uav.DebugDisplay();
	*/
	
	/*
	ShootingModel shootingModel;
	std::cout << "UAV adress " << &uav;
	std::cout << "\nADSP adress " << &adspSystem;
	shootingModel.StartCalculations(adspSystem, uav);*/


	//Database debug
	/*Database db;
	db.InsertSmallArmsTable("Ak90", 850);*/


	//Pascal debug
	//Pascal pasc;
	//pasc.PascalMain();
	//pasc.MNK(300, 0, pasc.tp[3 - 1], pasc.tp[6 - 1], pasc.tp[9 - 1], 0, 300, 600, 900);
	//std::cout << "MNK return = " << pasc.zfp << "\n";


	//interpol debug
	/*try
	{
		for (int i = 0; i < 1000; i++)
		{
			auto start = std::chrono::high_resolution_clock::now();
			std::vector<double> dependentVariable{ 0.2, 0.38, 0.58, 0.76, 0.98, 1.16, 1.34, 1.52, 1.73, 1.94 };
			std::vector<double> independentVariable{ 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000 };
			auto k = Utilities::Interpol(independentVariable, dependentVariable, 800, 5);
			auto end = std::chrono::high_resolution_clock::now();
			std::chrono::duration<double> duration = end - start;
			std::cout << duration << std::endl;
		}
	}

	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}*/
	
	/*for (int i = 0; i < 1000; i++)
	{
		auto start = std::chrono::high_resolution_clock::now();
		double a = 1;
		double b = 2;
		auto c = a + b;
		
		auto end = std::chrono::high_resolution_clock::now();
		std::chrono::duration<double> duration = end - start;
		std::cout << duration << std::endl;
	}*/
	

	//aimingPoint debug
	/*std::vector<double> x;
	std::vector<double> y;
	std::vector<double> r;
	
	for (int i = 0; i<10000; i++)
	{
		RWS sm;
		auto random = sm.FindAimingPoint(259.86, 2);
		x.push_back(random[0]);
		y.push_back(random[1]);
		r.push_back(sqrt(pow(x[i], 2) + pow(y[i], 2)));

	
	//std::vector<double> x;
	//std::vector<double> y;
	//std::vector<double> r;
	//
	//for (int i = 0; i<10000; i++)
	//{
	//	ShootingModel sm;
	//	auto random = sm.aimingPoint(259.86);
	//	x.push_back(random[0]);
	//	y.push_back(random[1]);
	//	r.push_back(sqrt(pow(x[i], 2) + pow(y[i], 2)));

	//
	//	std::ofstream fxout;
	//	fxout.open("x.xlxs", std::ofstream::app);
	//	fxout << x[i] << std::endl;
	//	fxout.close();

	//	std::ofstream fyout;
	//	fyout.open("y.xlxs", std::ofstream::app);
	//	fyout << y[i] << std::endl;
	//	fyout.close();
	//	
	//	//std::cout << x[i] << std::endl;
	//	//std::cout << y[i] << std::endl;
	//	//std::cout << r[i] << std::endl;
	//	//std::cout << "-----------------------------" << std::endl;
	//}
	// 
	//std::cout << "-----------------------------" << std::endl;
	
	// Hit point debug
	/*
	Ammo measuresOfDispersionMap;
	measuresOfDispersionMap.InsertMeasuresOfDispersion(100, 0.2, 0.27, 2.1, 2.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(200, 0.38, 0.51, 5.1, 6.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(300, 0.58, 0.77, 2.1, 2.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(400, 0.76, 1.02, 5.1, 6.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(500, 0.98, 1.31, 2.1, 2.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(600, 1.16, 1.55, 5.1, 6.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(700, 1.34, 1.77, 2.1, 2.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(800, 1.52, 2.03, 5.1, 6.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(900, 1.73, 2.29, 5.1, 6.2);
	measuresOfDispersionMap.InsertMeasuresOfDispersion(1000, 1.94, 2.56, 5.1, 6.2);

	std::vector<double> x;
	std::vector<double> y;
	glm::vec2 aimingP;

	ShootingModel sm;
	aimingP = sm.FindAimingPoint(800);

	for (int i = 0; i < 10000; i++)
	{
		auto coord = sm.FindHitPoint(aimingP, 800, measuresOfDispersionMap.GetMeasuresOfDispersionMap());
		x.push_back(coord.x);
		y.push_back(coord.y);
		std::cout << x[i] << std::endl;

		std::ofstream fxout;
		fxout.open("x.xlxs", std::ofstream::app);
		fxout << coord.x <<'\n';
		fxout.close();

		std::ofstream fyout;
		fyout.open("y.xlxs", std::ofstream::app);
		fyout << coord.y << '\n';
		fyout.close();
	}
	
	std::sort(x.begin(), x.end());
	std::sort(y.begin(), y.end());

	std::cout << "------------" << std::endl;
	std::cout << x[5000] << std::endl;
	std::cout << y[5000] << std::endl;

	std::cout << "---------------" << std::endl;
	std::cout << aimingP[0] << std::endl;
	std::cout << aimingP[1] << std::endl;

	std::cout << "------------" << std::endl;
	
	std::cout << abs(x[1500]) + abs(x[8500]) << std::endl;
	std::cout << abs(y[1500]) + abs(y[8500]) << std::endl;
	
	std::cout << "------------" << std::endl;
	*/
	
	//curretRotationTime debug 
	/*try
	{
		RWSRotationParameters param;
		RWS rws;
		RWSCurrentPosition pos;
		LeadPointPositionForRWS leadp;

		param.SetTurretMinHorizontalAngle(-130);
		param.SetTurretMaxHorizontalAngle(10);

		param.SetTurretMinElevationAngle(-28);
		param.SetTurretMaxElevationAngle(60);

		param.SetTurretElevationRotationSpeed(92);
		param.SetTurretHorizontalRotationSpeed(126);



		pos.SetTurretCurrentHorizontalAngle(330);
		pos.SetTurretCurrentElevationAngle(0);

		leadp.SetHorizontalAngleToLeadPoint(270);
		leadp.SetElevationAngleToLeadPoint(90);
	
		auto start = std::chrono::high_resolution_clock::now();
		
		std::cout << rws.FindTurretRotationTime(pos, leadp, param, RWS::WithoutServo) << std::endl;
		auto end = std::chrono::high_resolution_clock::now();
		std::chrono::duration<double> duration = end - start;
		std::cout << duration << std::endl;

	}
	catch (const std::exception& e) 
	{
		std::cerr << "\n" << e.what() << "\n";
	}*/
	

	

	////VerticalOffsetFromDistance debug
	//SmallArms pkm;
	//// Углы падения для ПКМ - 7.62 х 54 R (из таблиц стрельб ПКМ)
	//pkm.InsertEstimatedAngleOfIncidence(100,  0.05);
	//pkm.InsertEstimatedAngleOfIncidence(200,  0.1166);
	//pkm.InsertEstimatedAngleOfIncidence(300,  0.1833);
	//pkm.InsertEstimatedAngleOfIncidence(400,  0.2833);
	//pkm.InsertEstimatedAngleOfIncidence(500,  0.4166);
	//pkm.InsertEstimatedAngleOfIncidence(600,  0.6);
	//pkm.InsertEstimatedAngleOfIncidence(700,  0.8333);
	//pkm.InsertEstimatedAngleOfIncidence(800,  1.1166);
	//pkm.InsertEstimatedAngleOfIncidence(900,  1.4666);
	//pkm.InsertEstimatedAngleOfIncidence(1000, 1.866);
	//pkm.InsertEstimatedAngleOfIncidence(1100, 2.35);
	//pkm.InsertEstimatedAngleOfIncidence(1200, 2.866);
	//pkm.InsertEstimatedAngleOfIncidence(1300, 3.433);
	//pkm.InsertEstimatedAngleOfIncidence(1400, 4.05);
	//pkm.InsertEstimatedAngleOfIncidence(1500, 4.733);

	//SmallArms gshg;
	//// Углы падения для ГШГ - 7.62 х 54 R (из таблиц стрельб ПКТ)
	//gshg.InsertEstimatedAngleOfIncidence(100, 0.05);
	//gshg.InsertEstimatedAngleOfIncidence(200, 0.1);
	//gshg.InsertEstimatedAngleOfIncidence(300, 0.1666);
	//gshg.InsertEstimatedAngleOfIncidence(400, 0.25);
	//gshg.InsertEstimatedAngleOfIncidence(500, 0.3666);
	//gshg.InsertEstimatedAngleOfIncidence(600, 0.5333);
	//gshg.InsertEstimatedAngleOfIncidence(700, 0.75);
	//gshg.InsertEstimatedAngleOfIncidence(800, 1.0166);
	//gshg.InsertEstimatedAngleOfIncidence(900, 1.35);
	//gshg.InsertEstimatedAngleOfIncidence(1000, 1.75);
	//gshg.InsertEstimatedAngleOfIncidence(1100, 2.1666);
	//gshg.InsertEstimatedAngleOfIncidence(1200, 2.65);
	//gshg.InsertEstimatedAngleOfIncidence(1300, 3.1833);
	//gshg.InsertEstimatedAngleOfIncidence(1400, 3.7833);
	//gshg.InsertEstimatedAngleOfIncidence(1500, 4.04);
	//gshg.InsertEstimatedAngleOfIncidence(1600, 5.1);
	//gshg.InsertEstimatedAngleOfIncidence(1700, 5.8833);
	//gshg.InsertEstimatedAngleOfIncidence(1800, 6.7666);
	//gshg.InsertEstimatedAngleOfIncidence(1900, 7.75);
	//gshg.InsertEstimatedAngleOfIncidence(2000, 8.8333);

	//RWS rws;
	//
	//for (int i = 0; i < 10000; i++)
	//{
	//	
	//	auto k = rws.FindVerticalOffsetFromDistance(1000.0, 0, gshg.GetEstimatedAngleOfIncidence());

	//	std::ofstream vert;
	//	vert.open("y.xlxs", std::ofstream::app);
	//	vert << k.y << '\n';
	//	vert.close();

	//	std::ofstream hor;
	//	hor.open("x.xlxs", std::ofstream::app);
	//	hor << k.x << '\n';
	//	hor.close();
	//}
	
	
	return 0;

}