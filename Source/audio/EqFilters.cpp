#include "EqFilters.h"

#include <complex>
#include <juce_dsp/juce_dsp.h>

using Coefficients = juce::dsp::IIR::ArrayCoefficients<float>;

static const EqStage passThrough{ 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };

EqStages makeEqStages(const EqSettings& settings, double sampleRate)
{
    EqStages stages;
    stages.fill(passThrough);

    if (!settings.enabled)
        return stages;

    const auto highestFrequency = static_cast<float>(sampleRate * 0.45);
    const auto limit = [highestFrequency](float frequency) { return juce::jmin(frequency, highestFrequency); };

    if (settings.lowCut > EqSettings::lowCutOff)
    {
        stages[0] = Coefficients::makeHighPass(sampleRate, limit(settings.lowCut), 0.541f);
        stages[1] = Coefficients::makeHighPass(sampleRate, limit(settings.lowCut), 1.307f);
    }

    for (size_t i = 0; i < settings.bands.size(); ++i)
    {
        const auto& band = settings.bands[i];
        stages[2 + i] = Coefficients::makePeakFilter(sampleRate, limit(band.frequency), band.q,
                                                     juce::Decibels::decibelsToGain(band.gain));
    }

    if (settings.highCut < EqSettings::highCutOff)
    {
        stages[6] = Coefficients::makeLowPass(sampleRate, limit(settings.highCut), 0.541f);
        stages[7] = Coefficients::makeLowPass(sampleRate, limit(settings.highCut), 1.307f);
    }

    return stages;
}

double getEqGain(const EqStages& stages, double frequency, double sampleRate)
{
    const auto angle = juce::MathConstants<double>::twoPi * frequency / sampleRate;
    const auto z = std::polar(1.0, -angle);

    std::complex<double> response = 1.0;

    for (const auto& stage : stages)
    {
        const auto polynomial = [&stage, z](size_t first)
        {
            return static_cast<double>(stage[first])
                 + static_cast<double>(stage[first + 1]) * z
                 + static_cast<double>(stage[first + 2]) * z * z;
        };

        response *= polynomial(0) / polynomial(3);
    }

    return juce::Decibels::gainToDecibels(std::abs(response));
}
