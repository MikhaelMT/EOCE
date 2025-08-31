#pragma once

#include "glm/glm.hpp"

#include <vector>
#include <set>

///Структура исходных параметров для расчета
struct InitialData {

    enum class InitialType {
        None,
        List,
        Array
    };

    struct Coordinates {
        ///Курсовая дальность
        double range;
        ///Курсовой параметр
        double parameter;
        ///Высота
        double height;
    };

    InitialType initType;

    ///Число симуляций для одной длины очереди burstLength
    size_t simulationCount;

    ///Наклонная дальность (только для статичной цели)
    std::vector<double> slantRangeC;

    ///Нормализованный вектор для определения угла "обзора" БПЛА (угла возвышения) (только для статичной цели)
    glm::dvec3 normalizedVectorAngle;

    ///Вектор исходных данных, x, y, z
    std::vector<Coordinates> initVector;

    ///Вектор скорости
    glm::dvec3 linearVelocity;

    ///Длина очереди
    size_t burstLength;

    ///Работное время
    ///Временный параметр
    double workTime;

    ///Боезапас
    size_t ammoCapacity;

    ///Номер для точки прицеливания
    size_t aimPoint;

    size_t GetBurstQuantity() const { return ammoCapacity / burstLength; }
};