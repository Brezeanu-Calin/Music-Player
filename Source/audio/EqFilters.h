#pragma once

#include "EqSettings.h"

using EqStage = std::array<float, 6>;
using EqStages = std::array<EqStage, 8>;

EqStages makeEqStages(const EqSettings& settings, double sampleRate);
double getEqGain(const EqStages& stages, double frequency, double sampleRate);
